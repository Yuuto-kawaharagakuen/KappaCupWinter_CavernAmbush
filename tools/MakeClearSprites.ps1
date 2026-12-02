Add-Type -AssemblyName System.Drawing

$root = Split-Path -Parent $PSScriptRoot
$srcDir = Join-Path $root "MaxData\textures\ui"
$outDir = Join-Path $root "Game\Assets\sprite"
$texconv = "C:\my\02_Git\01_k2Engine\GameTemplate\tools\3dsMaxScripts\texconv.exe"
New-Item -ItemType Directory -Force $srcDir | Out-Null
$rand = New-Object System.Random 20261202

function New-Canvas([int]$w, [int]$h) {
	$bmp = New-Object System.Drawing.Bitmap $w, $h, ([System.Drawing.Imaging.PixelFormat]::Format32bppArgb)
	$g = [System.Drawing.Graphics]::FromImage($bmp)
	$g.SmoothingMode = [System.Drawing.Drawing2D.SmoothingMode]::AntiAlias
	$g.Clear([System.Drawing.Color]::Transparent)
	return @($bmp, $g)
}

function Save-Png($bmp, $g, [string]$name) {
	$g.Dispose()
	$path = Join-Path $srcDir "$name.png"
	$bmp.Save($path, [System.Drawing.Imaging.ImageFormat]::Png)
	$bmp.Dispose()
	& $texconv -f BC7_UNORM -srgb -y -o $outDir $path | Out-Null
}

function Remove-Pores($g, [int]$size, [int]$count, [int]$maxRadius) {
	$g.CompositingMode = [System.Drawing.Drawing2D.CompositingMode]::SourceCopy
	$clear = New-Object System.Drawing.SolidBrush ([System.Drawing.Color]::FromArgb(0, 255, 255, 255))
	for ($i = 0; $i -lt $count; $i++) {
		$r = $rand.Next(1, $maxRadius)
		$g.FillEllipse($clear, $rand.Next(0, $size), $rand.Next(0, $size), $r, $r)
	}
	$clear.Dispose()
	$g.CompositingMode = [System.Drawing.Drawing2D.CompositingMode]::SourceOver
}

$bmp, $g = New-Canvas 256 16
for ($x = 0; $x -lt 256; $x++) {
	$t = $x / 255.0
	$a = [int](255 * (1.0 - $t * $t * (3.0 - 2.0 * $t)))
	$brush = New-Object System.Drawing.SolidBrush ([System.Drawing.Color]::FromArgb($a, 255, 255, 255))
	$g.FillRectangle($brush, $x, 0, 1, 16)
	$brush.Dispose()
}
Save-Png $bmp $g "UI_GradLeft"

$bmp, $g = New-Canvas 512 512
$white = [System.Drawing.Color]::White
$outer = New-Object System.Drawing.Pen $white, 18
$inner = New-Object System.Drawing.Pen $white, 6
for ($i = 0; $i -lt 3; $i++) {
	$j = $rand.NextDouble() * 3.0 - 1.5
	$g.DrawEllipse($outer, 30 + $j, 30 - $j, 452, 452)
	$g.DrawEllipse($inner, 62 - $j, 62 + $j, 388, 388)
}
Remove-Pores $g 512 900 9
Save-Png $bmp $g "UI_StampRing"

$bmp, $g = New-Canvas 512 512
$ink = New-Object System.Drawing.SolidBrush $white
for ($i = 0; $i -lt 30; $i++) {
	$angle = $rand.NextDouble() * [Math]::PI * 2
	$dist = $rand.NextDouble() * 70
	$r = 70 + $rand.NextDouble() * 70
	$cx = 256 + [Math]::Cos($angle) * $dist
	$cy = 256 + [Math]::Sin($angle) * $dist
	$g.FillEllipse($ink, [float]($cx - $r), [float]($cy - $r), [float]($r * 2), [float]($r * 2))
}
for ($i = 0; $i -lt 22; $i++) {
	$angle = $rand.NextDouble() * [Math]::PI * 2
	$dist = 170 + $rand.NextDouble() * 70
	$r = 3 + $rand.NextDouble() * 14 * (1.0 - ($dist - 170) / 70.0)
	$cx = 256 + [Math]::Cos($angle) * $dist
	$cy = 256 + [Math]::Sin($angle) * $dist
	$g.FillEllipse($ink, [float]($cx - $r), [float]($cy - $r), [float]($r * 2), [float]($r * 2))
}
Remove-Pores $g 512 500 6
Save-Png $bmp $g "UI_InkSplat"

foreach ($letter in @("S", "A", "B", "C")) {
	$bmp, $g = New-Canvas 256 256
	$g.TextRenderingHint = [System.Drawing.Text.TextRenderingHint]::AntiAliasGridFit
	$font = New-Object System.Drawing.Font "Arial Black", 200, ([System.Drawing.FontStyle]::Bold), ([System.Drawing.GraphicsUnit]::Pixel)
	$format = New-Object System.Drawing.StringFormat
	$format.Alignment = [System.Drawing.StringAlignment]::Center
	$format.LineAlignment = [System.Drawing.StringAlignment]::Center
	$g.DrawString($letter, $font, [System.Drawing.Brushes]::White, (New-Object System.Drawing.RectangleF 0, 8, 256, 256), $format)
	Remove-Pores $g 256 260 5
	Save-Png $bmp $g "UI_Rank_$letter"
}

$bmp, $g = New-Canvas 64 16
for ($x = 0; $x -lt 64; $x++) {
	$t = [Math]::Abs($x - 31.5) / 32.0
	$a = [int](255 * (1.0 - $t) * (1.0 - $t))
	for ($y = 0; $y -lt 16; $y++) {
		$v = [Math]::Abs($y - 7.5) / 8.0
		$alpha = [int]($a * (1.0 - $v * $v))
		$bmp.SetPixel($x, $y, [System.Drawing.Color]::FromArgb([Math]::Max(0, $alpha), 255, 255, 255))
	}
}
Save-Png $bmp $g "UI_Spark"

$bmp, $g = New-Canvas 96 96
$g.TextRenderingHint = [System.Drawing.Text.TextRenderingHint]::AntiAliasGridFit
$fill = New-Object System.Drawing.SolidBrush ([System.Drawing.Color]::FromArgb(235, 70, 160, 60))
$edge = New-Object System.Drawing.Pen ([System.Drawing.Color]::FromArgb(255, 245, 240, 230)), 5
$g.FillEllipse($fill, 8, 8, 80, 80)
$g.DrawEllipse($edge, 8, 8, 80, 80)
$font = New-Object System.Drawing.Font "Arial", 40, ([System.Drawing.FontStyle]::Bold), ([System.Drawing.GraphicsUnit]::Pixel)
$format = New-Object System.Drawing.StringFormat
$format.Alignment = [System.Drawing.StringAlignment]::Center
$g.DrawString("A", $font, [System.Drawing.Brushes]::White, (New-Object System.Drawing.RectangleF 0, 22, 96, 60), $format)
Save-Png $bmp $g "UI_ButtonA"
