param(
	[string]$DoorDir = "$env:USERPROFILE\Downloads\PolyHaven\large_castle_door",
	[string]$MetalTexture = "$env:USERPROFILE\Downloads\PolyHaven\rusty_metal_04\rusty_metal_04_diff_1k.jpg",
	[string]$OutDir = "$PSScriptRoot\..\MaxData\textures\props",
	[double]$Tile = 2.0,
	[double]$PlateBrightness = 0.72,
	[double]$DetailStrength = 0.95,
	[double]$FittingBrightness = 0.85
)

Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @"
using System;
using System.Drawing;
using System.Drawing.Imaging;
using System.Runtime.InteropServices;

public static class IronDoorTexture
{
	static byte[] Load(Bitmap src, int w, int h)
	{
		using (Bitmap bmp = new Bitmap(w, h, PixelFormat.Format32bppArgb))
		{
			using (Graphics g = Graphics.FromImage(bmp))
			{
				g.InterpolationMode = System.Drawing.Drawing2D.InterpolationMode.HighQualityBicubic;
				g.DrawImage(src, 0, 0, w, h);
			}
			BitmapData data = bmp.LockBits(new Rectangle(0, 0, w, h), ImageLockMode.ReadOnly, PixelFormat.Format32bppArgb);
			byte[] buf = new byte[w * h * 4];
			Marshal.Copy(data.Scan0, buf, 0, buf.Length);
			bmp.UnlockBits(data);
			return buf;
		}
	}

	static double Lum(byte[] b, int i)
	{
		return (b[i + 2] * 0.299 + b[i + 1] * 0.587 + b[i] * 0.114) / 255.0;
	}

	public static void Make(string doorPath, string maskPath, string metalPath, string outPath, double tile, double plateBrightness, double detailStrength, double fittingBrightness)
	{
		using (Bitmap door = new Bitmap(doorPath))
		using (Bitmap mask = new Bitmap(maskPath))
		using (Bitmap metal = new Bitmap(metalPath))
		{
			int w = door.Width;
			int h = door.Height;
			byte[] d = Load(door, w, h);
			byte[] m = Load(mask, w, h);
			int mw = metal.Width;
			int mh = metal.Height;
			byte[] r = Load(metal, mw, mh);

			double sum = 0.0;
			double weight = 0.0;
			for (int i = 0; i < d.Length; i += 4)
			{
				double wood = 1.0 - m[i + 1] / 255.0;
				sum += Lum(d, i) * wood;
				weight += wood;
			}
			double woodAverage = weight > 0.0 ? sum / weight : 0.5;

			byte[] o = new byte[d.Length];
			for (int y = 0; y < h; y++)
			{
				for (int x = 0; x < w; x++)
				{
					int i = (y * w + x) * 4;
					double metalRate = m[i + 1] / 255.0;
					double detail = Lum(d, i) / woodAverage;
					detail = 1.0 + (detail - 1.0) * detailStrength;
					detail = Math.Max(0.15, Math.Min(1.6, detail));
					int mx = (int)(x * tile) % mw;
					int my = (int)(y * tile) % mh;
					int j = (my * mw + mx) * 4;
					for (int c = 0; c < 3; c++)
					{
						double plate = r[j + c] / 255.0 * plateBrightness * detail;
						double fitting = d[i + c] / 255.0 * fittingBrightness;
						double v = plate * (1.0 - metalRate) + fitting * metalRate;
						o[i + c] = (byte)Math.Max(0.0, Math.Min(255.0, v * 255.0 + 0.5));
					}
					o[i + 3] = 255;
				}
			}

			using (Bitmap result = new Bitmap(w, h, PixelFormat.Format32bppArgb))
			{
				BitmapData data = result.LockBits(new Rectangle(0, 0, w, h), ImageLockMode.WriteOnly, PixelFormat.Format32bppArgb);
				Marshal.Copy(o, 0, data.Scan0, o.Length);
				result.UnlockBits(data);
				result.Save(outPath, ImageFormat.Png);
			}
		}
	}
}
"@

$outDirFull = [System.IO.Path]::GetFullPath($OutDir)
New-Item -ItemType Directory -Force $outDirFull | Out-Null
$outPath = Join-Path $outDirFull "Prop_IronDoor_diff.png"
[IronDoorTexture]::Make(
	(Join-Path $DoorDir "large_castle_door_diff_1k.jpg"),
	(Join-Path $DoorDir "large_castle_door_metal_1k.png"),
	$MetalTexture, $outPath, $Tile, $PlateBrightness, $DetailStrength, $FittingBrightness)
Copy-Item (Join-Path $DoorDir "large_castle_door_nor_dx_1k.jpg") (Join-Path $outDirFull "Prop_IronDoor_nor.jpg") -Force
Write-Output $outPath
