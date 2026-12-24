# Zeichnet den Rentierschlitten der Schnee-Animation und schreibt xmas_sprites.h (PowerShell 7).
# Draws the reindeer sleigh of the snow animation and writes xmas_sprites.h (PowerShell 7).
param(
    [string]$Out = (Join-Path $PSScriptRoot '..\xmas_sprites.h'),
    [string]$Preview = ''
)

Add-Type -AssemblyName System.Drawing

# Palette: Index 0 = Lichtsaum, sonst die Farben der Figuren / index 0 = rim light, otherwise the figure colours
$pal = @('ffe9b0', 'b9773c', '7d4a22', 'e8c48a', 'c81e28', '8c1018', 'f2c230', 'ffffff',
         'f4c29a', '2f7a3c', '1c1008', 'ff3b30', '9a6a12', 'd9d9e6', '5a3216', '000000')

function Color([string]$hex) { [System.Drawing.ColorTranslator]::FromHtml("#$hex") }
function Brush([int]$i) { New-Object System.Drawing.SolidBrush (Color $pal[$i]) }
function PenOf([int]$i, [single]$w) {
    $p = New-Object System.Drawing.Pen (Color $pal[$i]), $w
    $p.StartCap = 'Round'; $p.EndCap = 'Round'; $p.LineJoin = 'Round'
    $p
}
function Pt([single]$x, [single]$y) { New-Object System.Drawing.PointF $x, $y }
function Oval($g, [int]$c, $cx, $cy, $rx, $ry) { $g.FillEllipse((Brush $c), [single]($cx - $rx), [single]($cy - $ry), [single](2 * $rx), [single](2 * $ry)) }
function Poly($g, [int]$c, [single[]]$xy) {
    $pts = for ($i = 0; $i -lt $xy.Count; $i += 2) { Pt $xy[$i] $xy[$i + 1] }
    $g.FillPolygon((Brush $c), [System.Drawing.PointF[]]$pts)
}
function Line($g, [int]$c, $w, $x0, $y0, $x1, $y1) { $g.DrawLine((PenOf $c $w), [single]$x0, [single]$y0, [single]$x1, [single]$y1) }

# Ein Bein aus zwei Gliedern; Winkel in Grad gegen die Senkrechte, positiv = nach vorn (links)
# One leg of two segments; angle in degrees from the vertical, positive = forward (left)
function Leg($g, [int]$c, $hx, $hy, $a1, $a2) {
    $r1 = $a1 * [math]::PI / 180; $r2 = $a2 * [math]::PI / 180
    $kx = $hx - 17 * [math]::Sin($r1); $ky = $hy + 17 * [math]::Cos($r1)
    $fx = $kx - 17 * [math]::Sin($r2); $fy = $ky + 17 * [math]::Cos($r2)
    Line $g $c 6 $hx $hy $kx $ky
    Line $g $c 4.5 $kx $ky $fx $fy
    Line $g 10 5 $fx $fy ($fx - 1) ($fy + 1)
}

function Reindeer($g, $x, $y, $phase, [bool]$lead) {
    $s = [math]::Sin($phase * [math]::PI / 2); $co = [math]::Cos($phase * [math]::PI / 2)
    $y = $y - 2.5 * $co
    # hintere Beine dunkler / far legs darker
    Leg $g 14 ($x - 14) ($y + 6) (38 + 30 * $co) (12 + 46 * $co)
    Leg $g 14 ($x + 16) ($y + 5) (-30 - 28 * $s) (-58 - 30 * $s)
    Oval $g 1 $x $y 28 13
    Oval $g 3 ($x + 24) ($y - 3) 6 8
    Poly $g 1 @(($x - 24), ($y - 4), ($x - 38), ($y - 28), ($x - 27), ($y - 33), ($x - 8), ($y - 11))
    Oval $g 3 ($x - 19) ($y - 1) 7 9
    Leg $g 2 ($x - 20) ($y + 7) (46 + 32 * $s) (18 + 50 * $s)
    Leg $g 2 ($x + 21) ($y + 6) (-40 + 26 * $co) (-68 + 34 * $co)
    Poly $g 1 @(($x + 25), ($y - 8), ($x + 36), ($y - 17), ($x + 30), ($y - 2))
    # Geweih / antlers
    foreach ($off in 0, 7) {
        $c = if ($off) { 3 } else { 3 }
        $ax = $x - 33 + $off; $ay = $y - 37
        Line $g $c 3.4 $ax $ay ($ax + 3) ($ay - 13)
        Line $g $c 3 ($ax + 3) ($ay - 13) ($ax + 13) ($ay - 20)
        Line $g $c 2.6 ($ax + 2) ($ay - 8) ($ax - 7) ($ay - 16)
        Line $g $c 2.6 ($ax + 7) ($ay - 16) ($ax + 6) ($ay - 24)
    }
    # Kopf / head
    Oval $g 1 ($x - 37) ($y - 32) 11 8
    Poly $g 1 @(($x - 41), ($y - 39), ($x - 55), ($y - 30), ($x - 52), ($y - 24), ($x - 36), ($y - 25))
    Poly $g 2 @(($x - 29), ($y - 37), ($x - 17), ($y - 44), ($x - 24), ($y - 32))
    Oval $g 10 ($x - 40) ($y - 34) 2 2.2
    if ($lead) { Oval $g 11 ($x - 54) ($y - 28) 4.6 4.4 } else { Oval $g 10 ($x - 54) ($y - 28) 3 2.8 }
    # Halsband mit Schelle / collar with a bell
    Line $g 4 4 ($x - 31) ($y - 23) ($x - 19) ($y - 13)
    Oval $g 6 ($x - 29) ($y - 18) 3 3
}

function Sleigh($g, $x, $y) {
    # Sack
    Oval $g 9 ($x + 34) ($y - 22) 25 24
    Poly $g 9 @(($x + 34), ($y - 42), ($x + 25), ($y - 58), ($x + 47), ($y - 55), ($x + 42), ($y - 40))
    Line $g 6 4 ($x + 29) ($y - 45) ($x + 46) ($y - 43)
    # Santa
    Oval $g 4 ($x - 6) ($y - 18) 18 22
    Line $g 4 9 ($x - 12) ($y - 24) ($x - 33) ($y - 14)
    Oval $g 7 ($x - 34) ($y - 13) 5 5
    Oval $g 8 ($x - 8) ($y - 45) 10 10
    Poly $g 7 @(($x - 20), ($y - 45), ($x + 3), ($y - 42), ($x - 3), ($y - 28), ($x - 14), ($y - 24), ($x - 19), ($y - 33))
    Oval $g 8 ($x - 12) ($y - 45) 7 4
    Oval $g 10 ($x - 12) ($y - 48) 1.6 1.8
    Poly $g 4 @(($x - 19), ($y - 52), ($x - 4), ($y - 70), ($x + 16), ($y - 62), ($x + 3), ($y - 52))
    Line $g 7 6 ($x - 18) ($y - 52) ($x + 2) ($y - 52)
    Oval $g 7 ($x + 16) ($y - 62) 5.5 5.5
    # Schlittenkorpus / body of the sleigh
    $p = New-Object System.Drawing.Drawing2D.GraphicsPath
    $p.AddBezier((Pt ($x - 56) ($y - 10)), (Pt ($x - 40) ($y - 12)), (Pt ($x - 30) ($y + 2)), (Pt ($x - 8) ($y - 2)))
    $p.AddBezier((Pt ($x - 8) ($y - 2)), (Pt ($x + 25) ($y - 6)), (Pt ($x + 48) ($y - 12)), (Pt ($x + 62) ($y - 40)))
    $p.AddBezier((Pt ($x + 62) ($y - 40)), (Pt ($x + 78) ($y - 20)), (Pt ($x + 66) ($y + 24)), (Pt ($x + 34) ($y + 26)))
    $p.AddLine((Pt ($x + 34) ($y + 26)), (Pt ($x - 34) ($y + 26)))
    $p.AddBezier((Pt ($x - 34) ($y + 26)), (Pt ($x - 52) ($y + 22)), (Pt ($x - 58) ($y + 8)), (Pt ($x - 56) ($y - 10)))
    $p.CloseFigure()
    $g.FillPath((Brush 4), $p)
    $g.DrawPath((PenOf 6 3.6), $p)
    $g.DrawBezier((PenOf 6 3), (Pt ($x - 40) ($y + 12)), (Pt ($x - 10) ($y + 22)), (Pt ($x + 34) ($y + 18)), (Pt ($x + 54) ($y - 8)))
    Oval $g 6 ($x + 6) ($y + 8) 5 5
    # Kufen / runners
    Line $g 6 4 ($x - 24) ($y + 26) ($x - 30) ($y + 40)
    Line $g 6 4 ($x + 30) ($y + 26) ($x + 36) ($y + 40)
    $r = PenOf 6 5.5
    $g.DrawBezier($r, (Pt ($x + 66) ($y + 36)), (Pt ($x + 40) ($y + 44)), (Pt ($x - 30) ($y + 43)), (Pt ($x - 52) ($y + 38)))
    $g.DrawBezier($r, (Pt ($x - 52) ($y + 38)), (Pt ($x - 74) ($y + 32)), (Pt ($x - 74) ($y + 8)), (Pt ($x - 60) ($y + 12)))
}

# Zeichenflaeche in Einheiten 470 x 140, alle Figuren fliegen nach links / canvas of 470 x 140 units, flying to the left
$UW = 470; $UH = 140

function Frame([int]$w, [int]$h, [int]$phase) {
    $ss = 4
    $big = New-Object System.Drawing.Bitmap ($w * $ss), ($h * $ss), ([System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
    $g = [System.Drawing.Graphics]::FromImage($big)
    $g.SmoothingMode = 'AntiAlias'
    $g.Clear([System.Drawing.Color]::Transparent)
    $g.ScaleTransform([single]($w * $ss / $UW), [single]($h * $ss / $UH))
    # Zuegel / reins
    $hand = Pt 366 71
    foreach ($nx in 45, 141, 237) { $g.DrawBezier((PenOf 6 2.2), (Pt $nx 73), (Pt ($nx + 40) 100), (Pt 320 98), $hand) }
    Reindeer $g 72 88 $phase $true
    Reindeer $g 168 88 (($phase + 1) % 4) $false
    Reindeer $g 264 88 (($phase + 2) % 4) $false
    Sleigh $g 398 84
    $g.Dispose()
    $small = New-Object System.Drawing.Bitmap $w, $h, ([System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
    $g2 = [System.Drawing.Graphics]::FromImage($small)
    $g2.InterpolationMode = 'HighQualityBicubic'
    $g2.PixelOffsetMode = 'HighQuality'
    $g2.DrawImage($big, 0, 0, $w, $h)
    $g2.Dispose(); $big.Dispose()
    $small
}

# Ein Byte je Pixel: oben Palettenindex, unten Deckkraft 0..15; um die Figuren liegt ein schwacher Lichtsaum
# One byte per pixel: palette index high, opacity 0..15 low; a faint rim light surrounds the figures
Add-Type -ReferencedAssemblies System.Drawing.Common, System.Drawing.Primitives, System.Private.Windows.GdiPlus -TypeDefinition @'
using System;
using System.Drawing;
public static class XmasPack {
    public static byte[] Run(Bitmap b, int[] pal) {
        int w = b.Width, h = b.Height;
        var o = new byte[w * h];
        var a = new int[w, h];
        for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) a[x, y] = b.GetPixel(x, y).A;
        for (int y = 0; y < h; y++) for (int x = 0; x < w; x++) {
            Color c = b.GetPixel(x, y);
            if (c.A >= 60) {
                int best = 1, bd = int.MaxValue;
                for (int i = 1; i < pal.Length; i++) {
                    int dr = c.R - ((pal[i] >> 16) & 255), dg = c.G - ((pal[i] >> 8) & 255), db = c.B - (pal[i] & 255);
                    int d = dr * dr + dg * dg + db * db;
                    if (d < bd) { bd = d; best = i; }
                }
                o[y * w + x] = (byte)((best << 4) | Math.Min(15, (c.A * 15 + 127) / 255));
            } else {
                int m = 0;
                for (int dy = -1; dy <= 1; dy++) for (int dx = -1; dx <= 1; dx++) {
                    int xx = x + dx, yy = y + dy;
                    if (xx >= 0 && yy >= 0 && xx < w && yy < h) m = Math.Max(m, a[xx, yy]);
                }
                int glow = m * 6 / 255;
                if (glow > 0) o[y * w + x] = (byte)glow;
            }
        }
        return o;
    }
}
'@

$palInt = [int[]]($pal | ForEach-Object { [Convert]::ToInt32($_, 16) })
$sets = @(
    @{ Guard = '#if BOARD_RGB_PANEL'; W = 252; H = 75 },
    @{ Guard = '#else'; W = 134; H = 40 }
)

$sb = [System.Text.StringBuilder]::new()
[void]$sb.AppendLine('#pragma once')
[void]$sb.AppendLine('')
[void]$sb.AppendLine('// Erzeugt von tools/make_xmas_sprites.ps1, nicht von Hand aendern.')
[void]$sb.AppendLine('// Generated by tools/make_xmas_sprites.ps1, do not edit by hand.')
[void]$sb.AppendLine('')
[void]$sb.AppendLine('static const uint32_t XMAS_PALETTE[16] = {')
[void]$sb.AppendLine('    ' + (($pal | ForEach-Object { "0x$_" }) -join ', '))
[void]$sb.AppendLine('};')
[void]$sb.AppendLine('')

$sheet = $null
$row = 0
foreach ($set in $sets) {
    $w = $set.W; $h = $set.H
    [void]$sb.AppendLine($set.Guard)
    [void]$sb.AppendLine("static constexpr int XMAS_SLEIGH_W = $w;")
    [void]$sb.AppendLine("static constexpr int XMAS_SLEIGH_H = $h;")
    [void]$sb.AppendLine("static const uint8_t XMAS_SLEIGH[4][$($w * $h)] = {")
    if ($Preview -and -not $sheet) {
        $sheet = New-Object System.Drawing.Bitmap ($w * 2), ($h * 2)
        $sg = [System.Drawing.Graphics]::FromImage($sheet)
        $sg.Clear((Color '10234a'))
    }
    for ($f = 0; $f -lt 4; $f++) {
        $bmp = Frame $w $h $f
        $bytes = [XmasPack]::Run($bmp, $palInt)
        [void]$sb.AppendLine('  {')
        for ($i = 0; $i -lt $bytes.Length; $i += 32) {
            $end = [math]::Min($i + 31, $bytes.Length - 1)
            [void]$sb.AppendLine('    ' + (($bytes[$i..$end]) -join ',') + ',')
        }
        [void]$sb.AppendLine('  },')
        if ($Preview -and $row -eq 0) { $sg.DrawImage($bmp, ($f % 2) * $w, [math]::Floor($f / 2) * $h, $w, $h) }
        $bmp.Dispose()
    }
    [void]$sb.AppendLine('};')
    $row++
}
[void]$sb.AppendLine('#endif')

Set-Content -Path $Out -Value $sb.ToString() -Encoding ascii -NoNewline
if ($Preview) { $sg.Dispose(); $sheet.Save($Preview, [System.Drawing.Imaging.ImageFormat]::Png); $sheet.Dispose() }
"geschrieben / written: $Out"
