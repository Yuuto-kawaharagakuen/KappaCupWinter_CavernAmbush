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

function Add-Scratches([System.Drawing.Graphics]$g, [int]$size, [int]$count, [int]$alphaMin, [int]$alphaMax, [int[]]$rgb, [int]$lengthMax, [float]$width) {
	for ($i = 0; $i -lt $count; $i++) {
		$pen = New-Object System.Drawing.Pen ([System.Drawing.Color]::FromArgb($rand.Next($alphaMin, $alphaMax), $rgb[0], $rgb[1], $rgb[2])), $width
		$x = $rand.Next(0, $size); $y = $rand.Next(0, $size)
		$angle = $rand.NextDouble() * [Math]::PI
		$length = $rand.Next(6, $lengthMax)
		$points = @()
		$segments = $rand.Next(2, 5)
		for ($s = 0; $s -le $segments; $s++) {
			$t = $length * $s / $segments
			$bend = ($rand.NextDouble() - 0.5) * 3
			$points += New-Object System.Drawing.PointF ([float]($x + [Math]::Cos($angle) * $t + $bend)), ([float]($y + [Math]::Sin($angle) * $t * 0.55 + $bend))
		}
		$g.DrawLines($pen, [System.Drawing.PointF[]]$points)
		$pen.Dispose()
	}
}

$size = 1024
$bmp = New-Object System.Drawing.Bitmap $size, $size
$g = [System.Drawing.Graphics]::FromImage($bmp)
$g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
$g.Clear([System.Drawing.Color]::FromArgb(255, 40, 41, 43))
New-Noise $g $size 5000 22 @(20, 20, 22) 40
New-Noise $g $size 4000 18 @(70, 71, 74) 30
New-Noise $g $size 9000 40 @(58, 59, 62) 3
Add-Scratches $g $size 1400 10 45 @(150, 152, 156) 60 1
Add-Scratches $g $size 260 30 90 @(175, 176, 178) 110 1.2
Add-Scratches $g $size 90 40 110 @(16, 16, 17) 70 2
for ($i = 0; $i -lt 34; $i++) {
	$x = $rand.Next(60, $size - 60); $y = $rand.Next(60, $size - 60)
	$r = $rand.Next(5, 11)
	$halo = New-Object System.Drawing.SolidBrush ([System.Drawing.Color]::FromArgb(70, 120, 121, 124))
	$g.FillEllipse($halo, $x - $r * 1.8, $y - $r, $r * 3.6, $r * 2)
	$halo.Dispose()
	$core = New-Object System.Drawing.SolidBrush ([System.Drawing.Color]::FromArgb(200, 150, 148, 142))
	$g.FillEllipse($core, $x - $r * 0.5, $y - $r * 0.3, $r, $r * 0.6)
	$core.Dispose()
	for ($k = 0; $k -lt 5; $k++) {
		$pen = New-Object System.Drawing.Pen ([System.Drawing.Color]::FromArgb(80, 160, 160, 160)), 1
		$a = $rand.NextDouble() * [Math]::PI * 2
		$g.DrawLine($pen, $x, $y, [float]($x + [Math]::Cos($a) * $r * 2.6), [float]($y + [Math]::Sin($a) * $r * 1.4))
		$pen.Dispose()
	}
}
for ($i = 0; $i -lt 14; $i++) {
	$alpha = 60 - $i * 4
	$pen = New-Object System.Drawing.Pen ([System.Drawing.Color]::FromArgb($alpha, 105, 106, 108)), 2
	$g.DrawRectangle($pen, $i * 2, $i * 2, $size - 1 - $i * 4, $size - 1 - $i * 4)
	$pen.Dispose()
}
for ($y = 0; $y -lt 260; $y += 2) {
	$alpha = [int](70 * [Math]::Pow(1 - $y / 260.0, 1.6))
	$brush = New-Object System.Drawing.SolidBrush ([System.Drawing.Color]::FromArgb($alpha, 150, 124, 88))
	$g.FillRectangle($brush, 0, $size - 2 - $y, $size, 2)
	$brush.Dispose()
}
New-Noise $g $size 1800 70 @(165, 138, 98) 5
$g.Dispose()
$bmp.Save((Join-Path $outDir "Prop_RiotShield.png"), [System.Drawing.Imaging.ImageFormat]::Png)
$bmp.Dispose()

$size = 256
$bmp = New-Object System.Drawing.Bitmap $size, $size
$g = [System.Drawing.Graphics]::FromImage($bmp)
$g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
$g.Clear([System.Drawing.Color]::FromArgb(255, 150, 160, 162))
New-Noise $g $size 900 30 @(200, 208, 210) 20
$streak = New-Object System.Drawing.Drawing2D.LinearGradientBrush ((New-Object System.Drawing.Point 0, 0)), ((New-Object System.Drawing.Point $size, $size)), ([System.Drawing.Color]::FromArgb(0, 255, 255, 255)), ([System.Drawing.Color]::FromArgb(0, 255, 255, 255))
$blend = New-Object System.Drawing.Drawing2D.ColorBlend 3
$blend.Colors = @([System.Drawing.Color]::FromArgb(0, 255, 255, 255), [System.Drawing.Color]::FromArgb(110, 235, 242, 245), [System.Drawing.Color]::FromArgb(0, 255, 255, 255))
$blend.Positions = @(0.0, 0.45, 1.0)
$streak.InterpolationColors = $blend
$g.FillRectangle($streak, 0, 0, $size, $size)
Add-Scratches $g $size 160 40 140 @(235, 238, 240) 50 1
New-Noise $g $size 300 60 @(150, 128, 96) 6
for ($i = 0; $i -lt 10; $i++) {
	$pen = New-Object System.Drawing.Pen ([System.Drawing.Color]::FromArgb(90 - $i * 8, 70, 66, 60)), 2
	$g.DrawRectangle($pen, $i * 2, $i * 2, $size - 1 - $i * 4, $size - 1 - $i * 4)
	$pen.Dispose()
}
$g.Dispose()
$bmp.Save((Join-Path $outDir "Prop_ShieldGlass.png"), [System.Drawing.Imaging.ImageFormat]::Png)
$bmp.Dispose()

$size = 256
$bmp = New-Object System.Drawing.Bitmap $size, $size
$g = [System.Drawing.Graphics]::FromImage($bmp)
$g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
$g.Clear([System.Drawing.Color]::FromArgb(255, 30, 31, 32))
New-Noise $g $size 1500 30 @(60, 61, 64) 6
Add-Scratches $g $size 120 20 70 @(120, 121, 124) 30 1
$g.Dispose()
$bmp.Save((Join-Path $outDir "Prop_ShieldMetal.png"), [System.Drawing.Imaging.ImageFormat]::Png)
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
