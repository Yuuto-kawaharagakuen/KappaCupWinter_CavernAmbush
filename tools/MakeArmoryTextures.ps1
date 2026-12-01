Add-Type -AssemblyName System.Drawing
$outDir = Join-Path $PSScriptRoot "..\MaxData\textures\props"
New-Item -ItemType Directory -Force $outDir | Out-Null
$rand = New-Object System.Random 20261124

function New-Noise([System.Drawing.Graphics]$g, [int]$size, [int]$count, [int]$alphaMax, [int[]]$rgb, [int]$maxRadius) {
	for ($i = 0; $i -lt $count; $i++) {
		$a = $rand.Next(8, $alphaMax)
		$r = $rand.Next(1, $maxRadius)
		$brush = New-Object System.Drawing.SolidBrush ([System.Drawing.Color]::FromArgb($a, $rgb[0], $rgb[1], $rgb[2]))
		$g.FillEllipse($brush, $rand.Next(0, $size), $rand.Next(0, $size), $r, $r)
		$brush.Dispose()
	}
}

$size = 512
$bmp = New-Object System.Drawing.Bitmap $size, $size
$g = [System.Drawing.Graphics]::FromImage($bmp)
$g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
$g.Clear([System.Drawing.Color]::FromArgb(255, 74, 76, 74))
New-Noise $g $size 2600 60 @(30, 30, 28) 6
New-Noise $g $size 1600 55 @(120, 122, 118) 4
New-Noise $g $size 500 90 @(110, 62, 30) 18
New-Noise $g $size 300 70 @(70, 40, 22) 30
$pen = New-Object System.Drawing.Pen ([System.Drawing.Color]::FromArgb(70, 160, 160, 150)), 1
for ($i = 0; $i -lt 90; $i++) {
	$x = $rand.Next(0, $size); $y = $rand.Next(0, $size)
	$g.DrawLine($pen, $x, $y, $x + $rand.Next(-40, 40), $y + $rand.Next(-12, 12))
}
$edge = New-Object System.Drawing.Pen ([System.Drawing.Color]::FromArgb(255, 48, 49, 47)), 26
$g.DrawRectangle($edge, 13, 13, $size - 26, $size - 26)
$slit = New-Object System.Drawing.SolidBrush ([System.Drawing.Color]::FromArgb(255, 12, 12, 12))
$g.FillRectangle($slit, 150, 92, 212, 22)
$rivetDark = New-Object System.Drawing.SolidBrush ([System.Drawing.Color]::FromArgb(255, 34, 34, 32))
$rivetLight = New-Object System.Drawing.SolidBrush ([System.Drawing.Color]::FromArgb(255, 150, 150, 140))
for ($i = 0; $i -lt 8; $i++) {
	$p = 34 + $i * 63
	foreach ($pt in @(@($p, 30), @($p, ($size - 30)), @(30, $p), @(($size - 30), $p))) {
		$g.FillEllipse($rivetDark, $pt[0] - 8, $pt[1] - 8, 16, 16)
		$g.FillEllipse($rivetLight, $pt[0] - 5, $pt[1] - 6, 8, 8)
	}
}
$paint = New-Object System.Drawing.Pen ([System.Drawing.Color]::FromArgb(150, 150, 35, 28)), 18
$g.DrawLine($paint, 120, 420, 392, 200)
$g.Dispose()
$bmp.Save((Join-Path $outDir "Prop_RiotShield.png"), [System.Drawing.Imaging.ImageFormat]::Png)
$bmp.Dispose()

$size = 256
$bmp = New-Object System.Drawing.Bitmap $size, $size
$g = [System.Drawing.Graphics]::FromImage($bmp)
$g.Clear([System.Drawing.Color]::FromArgb(255, 196, 150, 58))
New-Noise $g $size 900 70 @(240, 205, 120) 5
New-Noise $g $size 700 60 @(120, 80, 25) 6
$g.Dispose()
$bmp.Save((Join-Path $outDir "Prop_Key.png"), [System.Drawing.Imaging.ImageFormat]::Png)
$bmp.Dispose()
