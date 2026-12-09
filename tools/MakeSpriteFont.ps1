param(
	[string]$FontDir = "$env:USERPROFILE\Downloads\GoogleFonts",
	[string]$Output = "$PSScriptRoot\..\Game\Assets\font\myfile_rounded.spritefont",
	[string]$PreviewPng = "",
	[int]$LineHeight = 124,
	[int]$Baseline = 94,
	[int]$TextureWidth = 2048
)

Add-Type -AssemblyName PresentationCore, WindowsBase

$fonts = @{
	Japanese = @{ File = "KleeOne-SemiBold.ttf"; Em = 98.0; Lift = 2.0; Tracking = -6.0 }
	Latin = @{ File = "IMFeENsc28P.ttf"; Em = 104.0; Lift = 0.0; Tracking = 3.0 }
	Digit = @{ File = "StardosStencil-Bold.ttf"; Em = 96.0; Lift = 0.0; Tracking = 2.0 }
}
foreach ($key in @($fonts.Keys)) {
	$path = Join-Path $FontDir $fonts[$key].File
	$fonts[$key].Typeface = New-Object System.Windows.Media.GlyphTypeface (New-Object System.Uri $path)
}

function Get-FontKey([int]$code) {
	if (($code -ge 0x30 -and $code -le 0x39) -or $code -eq 0x3A -or $code -eq 0x2E) { return "Digit" }
	if ($code -lt 0x80) { return "Latin" }
	return "Japanese"
}

$chars = New-Object 'System.Collections.Generic.SortedSet[int]'
for ($c = 32; $c -le 126; $c++) { [void]$chars.Add($c) }
$sourceDir = Join-Path $PSScriptRoot "..\Game"
Get-ChildItem $sourceDir -File -Include *.cpp, *.h -Recurse | Where-Object { $_.FullName -notmatch '\\x64\\' } | ForEach-Object {
	$text = [IO.File]::ReadAllText($_.FullName)
	foreach ($match in [regex]::Matches($text, 'L"((?:[^"\\]|\\.)*)"')) {
		foreach ($ch in $match.Groups[1].Value.ToCharArray()) {
			$code = [int]$ch
			if (($code -ge 0x2000 -and $code -le 0x206F) -or ($code -ge 0x2190 -and $code -le 0x27BF) -or ($code -ge 0x3000 -and $code -le 0x9FFF) -or ($code -ge 0xFF00 -and $code -le 0xFFEF)) { [void]$chars.Add($code) }
		}
	}
}

$glyphs = New-Object System.Collections.ArrayList
$missing = New-Object System.Collections.ArrayList
foreach ($code in $chars) {
	$key = Get-FontKey $code
	$font = $fonts[$key]
	$typeface = $font.Typeface
	$glyphIndex = 0
	if (-not $typeface.CharacterToGlyphMap.TryGetValue($code, [ref]$glyphIndex)) {
		[void]$missing.Add([char]$code)
		continue
	}
	$em = $font.Em
	$advance = $typeface.AdvanceWidths[$glyphIndex] * $em
	$pad = [int]($em * 0.5)
	$width = [int]($advance + $em) + $pad * 2
	$height = $LineHeight + $pad * 2
	$originX = $pad
	$originY = $pad + $Baseline - $font.Lift

	$entry = [ordered]@{ Code = $code; Width = 0; Height = 0; XOffset = 0.0; YOffset = 0.0; Advance = $advance + $font.Tracking; Pixels = $null }
	if ($code -ne 32 -and $code -ne 0x3000) {
		$indices = New-Object 'System.Collections.Generic.List[uint16]'
		$indices.Add([uint16]$glyphIndex)
		$advances = New-Object 'System.Collections.Generic.List[double]'
		$advances.Add($advance)
		$run = New-Object System.Windows.Media.GlyphRun ($typeface, 0, $false, $em, $indices, (New-Object System.Windows.Point $originX, $originY), $advances, $null, $null, $null, $null, $null, $null)
		$visual = New-Object System.Windows.Media.DrawingVisual
		$context = $visual.RenderOpen()
		$context.DrawGlyphRun([System.Windows.Media.Brushes]::White, $run)
		$context.Close()
		$bitmap = New-Object System.Windows.Media.Imaging.RenderTargetBitmap ($width, $height, 96, 96, [System.Windows.Media.PixelFormats]::Pbgra32)
		$bitmap.Render($visual)
		$stride = $width * 4
		$buffer = New-Object byte[] ($stride * $height)
		$bitmap.CopyPixels($buffer, $stride, 0)
		$minX = $width; $minY = $height; $maxX = -1; $maxY = -1
		for ($y = 0; $y -lt $height; $y++) {
			$row = $y * $stride
			for ($x = 0; $x -lt $width; $x++) {
				if ($buffer[$row + $x * 4 + 3] -gt 0) {
					if ($x -lt $minX) { $minX = $x }
					if ($x -gt $maxX) { $maxX = $x }
					if ($y -lt $minY) { $minY = $y }
					if ($y -gt $maxY) { $maxY = $y }
				}
			}
		}
		if ($maxX -ge 0) {
			$w = $maxX - $minX + 1
			$h = $maxY - $minY + 1
			$alpha = New-Object byte[] ($w * $h)
			for ($y = 0; $y -lt $h; $y++) {
				for ($x = 0; $x -lt $w; $x++) {
					$alpha[$y * $w + $x] = $buffer[($minY + $y) * $stride + ($minX + $x) * 4 + 3]
				}
			}
			$entry.Width = $w
			$entry.Height = $h
			$entry.XOffset = [float]($minX - $originX)
			$entry.YOffset = [float]($minY - $pad)
			$entry.Pixels = $alpha
		}
	}
	[void]$glyphs.Add($entry)
}

$spacing = 2
$x = $spacing; $y = $spacing; $shelf = 0
foreach ($g in ($glyphs | Sort-Object { -$_.Height })) {
	$w = [Math]::Max($g.Width, 1); $h = [Math]::Max($g.Height, 1)
	if ($x + $w + $spacing -gt $TextureWidth) { $x = $spacing; $y += $shelf + $spacing; $shelf = 0 }
	$g.Left = $x; $g.Top = $y
	$x += $w + $spacing
	if ($h -gt $shelf) { $shelf = $h }
}
$textureHeight = $y + $shelf + $spacing
$textureHeight = [int]([Math]::Ceiling($textureHeight / 4.0) * 4)
$texStride = $TextureWidth * 4
$texture = New-Object byte[] ($texStride * $textureHeight)
foreach ($g in $glyphs) {
	if ($null -eq $g.Pixels) { continue }
	for ($yy = 0; $yy -lt $g.Height; $yy++) {
		for ($xx = 0; $xx -lt $g.Width; $xx++) {
			$a = $g.Pixels[$yy * $g.Width + $xx]
			$index = ($g.Top + $yy) * $texStride + ($g.Left + $xx) * 4
			$texture[$index] = $a; $texture[$index + 1] = $a; $texture[$index + 2] = $a; $texture[$index + 3] = $a
		}
	}
}

$stream = New-Object IO.MemoryStream
$writer = New-Object IO.BinaryWriter $stream
$writer.Write([Text.Encoding]::ASCII.GetBytes("DXTKfont"))
$writer.Write([uint32]$glyphs.Count)
foreach ($g in ($glyphs | Sort-Object { $_.Code })) {
	$w = [Math]::Max($g.Width, 1); $h = [Math]::Max($g.Height, 1)
	$writer.Write([uint32]$g.Code)
	$writer.Write([int32]$g.Left); $writer.Write([int32]$g.Top)
	$writer.Write([int32]($g.Left + $w)); $writer.Write([int32]($g.Top + $h))
	$xOffset = if ($null -eq $g.Pixels) { 0.0 } else { $g.XOffset }
	$yOffset = if ($null -eq $g.Pixels) { 0.0 } else { $g.YOffset }
	$writer.Write([single]$xOffset)
	$writer.Write([single]$yOffset)
	$writer.Write([single]($g.Advance - $w - $xOffset))
}
$writer.Write([single]$LineHeight)
$writer.Write([uint32]0x3F)
$writer.Write([uint32]$TextureWidth)
$writer.Write([uint32]$textureHeight)
$writer.Write([uint32]28)
$writer.Write([uint32]$texStride)
$writer.Write([uint32]$textureHeight)
$writer.Write($texture)
$writer.Flush()
[IO.File]::WriteAllBytes([IO.Path]::GetFullPath($Output), $stream.ToArray())

if ($PreviewPng -ne "") {
	$inverted = New-Object byte[] $texture.Length
	for ($i = 0; $i -lt $texture.Length; $i++) { $inverted[$i] = if (($i % 4) -eq 3) { 255 } else { 255 - $texture[$i] } }
	$preview = [System.Windows.Media.Imaging.BitmapSource]::Create($TextureWidth, $textureHeight, 96, 96, [System.Windows.Media.PixelFormats]::Pbgra32, $null, $inverted, $texStride)
	$encoder = New-Object System.Windows.Media.Imaging.PngBitmapEncoder
	$encoder.Frames.Add([System.Windows.Media.Imaging.BitmapFrame]::Create($preview))
	$file = [IO.File]::Create($PreviewPng)
	$encoder.Save($file)
	$file.Close()
}

"glyphs=$($glyphs.Count) texture=${TextureWidth}x$textureHeight missing=$(-join $missing)"
