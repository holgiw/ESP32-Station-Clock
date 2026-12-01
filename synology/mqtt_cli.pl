#!/usr/bin/perl
# Kleiner MQTT-3.1.1-Client (nur Perl-Kernmodule) als Ersatz fuer mosquitto_pub / mosquitto_sub auf der Synology.
# Verhaelt sich wie die Mosquitto-Werkzeuge (QoS 0, ohne Anmeldung):
#   perl mqtt_cli.pl pub -h <host> -p <port> -t <thema> -m <text> [-r]
#   perl mqtt_cli.pl sub -h <host> -p <port> -t <thema> [-t <thema2>] [-v] [-R] [-C <anzahl>] [-W <sekunden>]   (-R: gespeicherte Nachrichten ignorieren)
# Small MQTT 3.1.1 client (Perl core modules only) as a replacement for mosquitto_pub / mosquitto_sub on the Synology.
# Behaves like the Mosquitto tools (QoS 0, no login).

use strict;
use warnings;
use IO::Socket::INET;
use IO::Select;

$| = 1;
my $mode = shift @ARGV // '';
my ($host, $port, @topics, $msg, $retain, $verbose, $count, $wait, $noretained) = ('localhost', 1883);
while (@ARGV) {
    my $a = shift @ARGV;
    if    ($a eq '-h') { $host = shift @ARGV }
    elsif ($a eq '-p') { $port = shift @ARGV }
    elsif ($a eq '-t') { push @topics, shift @ARGV }
    elsif ($a eq '-m') { $msg = shift @ARGV }
    elsif ($a eq '-r') { $retain = 1 }
    elsif ($a eq '-v') { $verbose = 1 }
    elsif ($a eq '-R') { $noretained = 1 }
    elsif ($a eq '-C') { $count = shift @ARGV }
    elsif ($a eq '-W') { $wait = shift @ARGV }
}
die "usage: mqtt_cli.pl pub|sub ...\n" unless ($mode eq 'pub' || $mode eq 'sub') && @topics;

sub enc_len { my $n = shift; my $s = ''; do { my $d = $n % 128; $n = int($n / 128); $d |= 128 if $n > 0; $s .= chr($d); } while ($n > 0); return $s; }
sub enc_str { my $s = shift; return pack('n', length $s) . $s; }

my $sock = IO::Socket::INET->new(PeerAddr => $host, PeerPort => $port, Proto => 'tcp', Timeout => 5) or exit 1;
my $sel = IO::Select->new($sock);
my $deadline = defined $wait ? time() + $wait : undef;

# genau $n Bytes lesen; undef bei Zeitablauf oder Verbindungsende / read exactly $n bytes; undef on timeout or connection end
sub read_exact {
    my ($n, $until) = @_;
    my $buf = '';
    while (length($buf) < $n) {
        my $t = 1;
        if (defined $until) { $t = $until - time(); return undef if $t <= 0; $t = 1 if $t > 1; }
        if ($sel->can_read($t)) {
            my $r = sysread($sock, my $chunk, $n - length($buf));
            return undef unless $r;
            $buf .= $chunk;
        }
        elsif (!defined $until) { return undef }
    }
    return $buf;
}

my $id = 'cli-' . $$ . '-' . int(rand(100000));
my $vh = enc_str('MQTT') . chr(4) . chr(2) . pack('n', 60) . enc_str($id);
syswrite($sock, chr(0x10) . enc_len(length $vh) . $vh);
my $ack = read_exact(4, time() + 5);
exit 1 unless defined $ack && ord(substr($ack, 0, 1)) == 0x20 && ord(substr($ack, 3, 1)) == 0;

if ($mode eq 'pub') {
    my $body = enc_str($topics[0]) . (defined $msg ? $msg : '');
    syswrite($sock, chr(0x30 | ($retain ? 1 : 0)) . enc_len(length $body) . $body);
    syswrite($sock, chr(0xE0) . chr(0));
    exit 0;
}

# sub
my $sb = pack('n', 1);
$sb .= enc_str($_) . chr(0) for @topics;
syswrite($sock, chr(0x82) . enc_len(length $sb) . $sb);
my $got = 0;
my $lastPing = time();
while (1) {
    exit 0 if defined $deadline && time() >= $deadline;
    if (time() - $lastPing > 30) { syswrite($sock, chr(0xC0) . chr(0)); $lastPing = time(); }
    next unless $sel->can_read(1);
    my $h = read_exact(1, undef);
    exit 0 unless defined $h;
    my $type = ord($h);
    my $len = 0; my $mul = 1;
    while (1) {
        my $b = read_exact(1, time() + 5);
        exit 1 unless defined $b;
        $b = ord($b);
        $len += ($b & 127) * $mul;
        $mul *= 128;
        last unless $b & 128;
    }
    my $body = $len ? read_exact($len, time() + 10) : '';
    exit 1 unless defined $body;
    if (($type >> 4) == 3) {
        my $tl = unpack('n', substr($body, 0, 2));
        my $topic = substr($body, 2, $tl);
        my $pos = 2 + $tl;
        $pos += 2 if (($type >> 1) & 3) > 0;
        my $payload = substr($body, $pos);
        next if $noretained && ($type & 1);   # -R: gespeicherte Nachrichten ignorieren / -R: ignore retained messages
        print $verbose ? "$topic $payload\n" : "$payload\n";
        $got++;
        exit 0 if defined $count && $got >= $count;
    }
}
