Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @"
using System;
using System.Drawing;
using System.Drawing.Imaging;

public static class CampfireTextureMaker
{
	const int SIZE = 512;

	static double Hash(int x, int y, int s)
	{
		unchecked
		{
			uint h = (uint)(x * 374761393 + y * 668265263 + s * 1274126177);
			h = (h ^ (h >> 13)) * 1274126177;
			h ^= h >> 16;
			return (h & 0xFFFFFF) / 16777215.0;
		}
	}

	static double Clamp(double v) { return v < 0.0 ? 0.0 : (v > 1.0 ? 1.0 : v); }
	static double Lerp(double a, double b, double t) { return a + (b - a) * t; }
	static int Wrap(int v, int n) { return ((v % n) + n) % n; }
	static double Smooth(double a, double b, double v) { double t = Clamp((v - a) / (b - a)); return t * t * (3.0 - 2.0 * t); }

	static double Noise(double x, double y, int nx, int ny, int s)
	{
		int ix = (int)Math.Floor(x), iy = (int)Math.Floor(y);
		double fx = x - ix, fy = y - iy;
		fx = fx * fx * (3.0 - 2.0 * fx);
		fy = fy * fy * (3.0 - 2.0 * fy);
		double a = Hash(Wrap(ix, nx), Wrap(iy, ny), s), b = Hash(Wrap(ix + 1, nx), Wrap(iy, ny), s);
		double c = Hash(Wrap(ix, nx), Wrap(iy + 1, ny), s), d = Hash(Wrap(ix + 1, nx), Wrap(iy + 1, ny), s);
		return Lerp(Lerp(a, b, fx), Lerp(c, d, fx), fy);
	}

	static double Fbm(double u, double v, int nx, int ny, int s)
	{
		double sum = 0.0, w = 0.5;
		for (int i = 0; i < 4; i++)
		{
			sum += Noise(u * nx, v * ny, nx, ny, s + i) * w;
			nx *= 2; ny *= 2; w *= 0.5;
		}
		return sum / 0.9375;
	}

	static void Cells(double u, double v, int n, int s, out double edge, out double id)
	{
		double x = u * n, y = v * n, d1 = 9.0, d2 = 9.0;
		int ix = (int)Math.Floor(x), iy = (int)Math.Floor(y);
		id = 0.0;
		for (int j = -1; j <= 1; j++)
		for (int i = -1; i <= 1; i++)
		{
			int cx = Wrap(ix + i, n), cy = Wrap(iy + j, n);
			double dx = ix + i + Hash(cx, cy, s) - x, dy = iy + j + Hash(cx, cy, s + 1) - y;
			double d = Math.Sqrt(dx * dx + dy * dy);
			if (d < d1) { d2 = d1; d1 = d; id = Hash(cx, cy, s + 2); }
			else if (d < d2) { d2 = d; }
		}
		edge = d2 - d1;
	}

	static int Byte(double v) { return (int)(Clamp(v) * 255.0); }

	public static void Ember(string path)
	{
		using (Bitmap bmp = new Bitmap(SIZE, SIZE, PixelFormat.Format24bppRgb))
		{
			for (int y = 0; y < SIZE; y++)
			for (int x = 0; x < SIZE; x++)
			{
				double u = (x + 0.5) / SIZE, v = (y + 0.5) / SIZE;
				double wu = u + (Fbm(u, v, 6, 6, 3) - 0.5) * 0.08, wv = v + (Fbm(u, v, 6, 6, 23) - 0.5) * 0.08;
				double edge, id;
				Cells(wu, wv, 19, 5, out edge, out id);
				double dx = u * 2.0 - 1.0, dy = v * 2.0 - 1.0;
				double center = Clamp(1.0 - Math.Sqrt(dx * dx + dy * dy));
				double crack = 1.0 - Smooth(0.0, 0.5, edge);
				double hot = Clamp(crack * (0.35 + center * 1.3) + Math.Max(0.0, id - 0.45) * center * 1.5);
				hot *= 0.12 + Smooth(0.4, 0.68, Fbm(u, v, 7, 7, 41)) * 1.1;
				double ash = 0.03 + Fbm(u, v, 24, 24, 61) * 0.06 + id * 0.02;
				double r = ash + hot * 1.25, g = ash * 0.92 + Math.Pow(Clamp(hot), 1.7) * 0.6, b = ash * 0.85 + Math.Pow(Clamp(hot), 4.0) * 0.2;
				bmp.SetPixel(x, y, Color.FromArgb(Byte(r), Byte(g), Byte(b)));
			}
			bmp.Save(path, ImageFormat.Png);
		}
	}

	public static void Log(string path)
	{
		using (Bitmap bmp = new Bitmap(SIZE, SIZE, PixelFormat.Format24bppRgb))
		{
			for (int y = 0; y < SIZE; y++)
			for (int x = 0; x < SIZE; x++)
			{
				double u = (x + 0.5) / SIZE, along = 1.0 - (y + 0.5) / SIZE;
				double warp = (Fbm(u, along, 5, 4, 7) - 0.5) * 0.12;
				double ridge = Math.Abs(Fbm(u + warp, along, 18, 3, 11) - 0.5) * 2.0;
				double bark = 0.35 + Smooth(0.02, 0.4, ridge) * 0.65;
				bark *= 0.75 + Fbm(u, along, 30, 14, 31) * 0.5;
				double r = 0.42 * bark, g = 0.29 * bark, b = 0.19 * bark;
				double char1 = Smooth(0.25, 0.65, along + (Fbm(u, along, 6, 6, 51) - 0.5) * 0.5);
				double black = 0.035 + bark * 0.06;
				r = Lerp(r, black * 1.05, char1);
				g = Lerp(g, black, char1);
				b = Lerp(b, black * 0.95, char1);
				bmp.SetPixel(x, y, Color.FromArgb(Byte(r), Byte(g), Byte(b)));
			}
			bmp.Save(path, ImageFormat.Png);
		}
	}
}
"@

$root = Split-Path -Parent $PSScriptRoot
$srcDir = Join-Path $root "MaxData\textures\effects"
$outDir = Join-Path $root "Game\Assets\modelData"
$texconv = "C:\my\02_Git\01_k2Engine\GameTemplate\tools\3dsMaxScripts\texconv.exe"
New-Item -ItemType Directory -Force $srcDir | Out-Null

$ember = Join-Path $srcDir "FX_CampEmber.png"
$log = Join-Path $srcDir "FX_CampLog.png"
[CampfireTextureMaker]::Ember($ember)
[CampfireTextureMaker]::Log($log)
foreach ($path in @($ember, $log)) {
	& $texconv -vflip -f BC7_UNORM -srgb -y -o $outDir $path | Out-Null
}