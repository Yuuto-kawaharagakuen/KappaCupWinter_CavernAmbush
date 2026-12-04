Add-Type -ReferencedAssemblies System.Drawing -TypeDefinition @'
using System;
using System.Drawing;
using System.Drawing.Imaging;
using System.Runtime.InteropServices;

public static class ExplosionTextureMaker
{
	const int SIZE = 256;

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

	static double Clamp(double v)
	{
		return v < 0.0 ? 0.0 : (v > 1.0 ? 1.0 : v);
	}

	static double Smooth(double e0, double e1, double v)
	{
		double t = Clamp((v - e0) / (e1 - e0));
		return t * t * (3.0 - 2.0 * t);
	}

	static double Noise(double x, double y, int s)
	{
		int ix = (int)Math.Floor(x);
		int iy = (int)Math.Floor(y);
		double fx = x - ix;
		double fy = y - iy;
		fx = fx * fx * (3.0 - 2.0 * fx);
		fy = fy * fy * (3.0 - 2.0 * fy);
		double a = Hash(ix, iy, s);
		double b = Hash(ix + 1, iy, s);
		double c = Hash(ix, iy + 1, s);
		double d = Hash(ix + 1, iy + 1, s);
		return a + (b - a) * fx + (c - a) * fy + (a - b - c + d) * fx * fy;
	}

	static double Fbm(double x, double y, int s)
	{
		double sum = 0.0;
		double amp = 0.5;
		for (int i = 0; i < 4; i++)
		{
			sum += Noise(x, y, s + i * 17) * amp;
			x *= 2.0;
			y *= 2.0;
			amp *= 0.5;
		}
		return sum / 0.9375;
	}

	static double FbmFine(double x, double y, int s)
	{
		double sum = 0.0;
		double amp = 0.5;
		double total = 0.0;
		for (int i = 0; i < 6; i++)
		{
			sum += Noise(x, y, s + i * 17) * amp;
			total += amp;
			double nx = x * 1.6 - y * 1.2;
			y = x * 1.2 + y * 1.6;
			x = nx;
			amp *= 0.55;
		}
		return sum / total;
	}

	static double Ridged(double x, double y, int s)
	{
		double sum = 0.0;
		double amp = 0.5;
		double total = 0.0;
		for (int i = 0; i < 5; i++)
		{
			double n = 1.0 - Math.Abs(Noise(x, y, s + i * 23) * 2.0 - 1.0);
			sum += n * n * amp;
			total += amp;
			double nx = x * 1.7 - y * 1.1;
			y = x * 1.1 + y * 1.7;
			x = nx;
			amp *= 0.5;
		}
		return sum / total;
	}

	static double AngleNoise(double angle, double freq, int s)
	{
		double t = (angle / (Math.PI * 2.0) + 0.5) * freq;
		int i0 = (int)Math.Floor(t);
		double f = t - i0;
		f = f * f * (3.0 - 2.0 * f);
		int n = (int)freq;
		double a = Hash(((i0 % n) + n) % n, 0, s);
		double b = Hash((((i0 + 1) % n) + n) % n, 0, s);
		return a + (b - a) * f;
	}

	static void Save(string path, double[] r, double[] g, double[] b, double[] a)
	{
		byte[] p = new byte[SIZE * SIZE * 4];
		for (int i = 0; i < SIZE * SIZE; i++)
		{
			p[i * 4] = (byte)(Clamp(b[i]) * 255.0);
			p[i * 4 + 1] = (byte)(Clamp(g[i]) * 255.0);
			p[i * 4 + 2] = (byte)(Clamp(r[i]) * 255.0);
			p[i * 4 + 3] = (byte)(Clamp(a[i]) * 255.0);
		}
		using (Bitmap bmp = new Bitmap(SIZE, SIZE, PixelFormat.Format32bppArgb))
		{
			BitmapData data = bmp.LockBits(new Rectangle(0, 0, SIZE, SIZE), ImageLockMode.WriteOnly, PixelFormat.Format32bppArgb);
			for (int y = 0; y < SIZE; y++)
			{
				Marshal.Copy(p, y * SIZE * 4, new IntPtr(data.Scan0.ToInt64() + y * data.Stride), SIZE * 4);
			}
			bmp.UnlockBits(data);
			bmp.Save(path, ImageFormat.Png);
		}
	}

	delegate void Pixel(double u, double v, double r, double angle, out double cr, out double cg, out double cb, out double ca);

	static void Make(string path, Pixel pixel)
	{
		double[] r = new double[SIZE * SIZE];
		double[] g = new double[SIZE * SIZE];
		double[] b = new double[SIZE * SIZE];
		double[] a = new double[SIZE * SIZE];
		for (int y = 0; y < SIZE; y++)
		{
			for (int x = 0; x < SIZE; x++)
			{
				double u = (x + 0.5) / SIZE * 2.0 - 1.0;
				double v = (y + 0.5) / SIZE * 2.0 - 1.0;
				double rr = Math.Sqrt(u * u + v * v);
				double angle = Math.Atan2(v, u);
				int i = y * SIZE + x;
				pixel(u, v, rr, angle, out r[i], out g[i], out b[i], out a[i]);
			}
		}
		Save(path, r, g, b, a);
	}

	public static void Fireball(string path)
	{
		Make(path, (double u, double v, double r, double angle, out double cr, out double cg, out double cb, out double ca) =>
		{
			double wx = FbmFine(u * 2.0 + 1.0, v * 2.0 + 5.0, 61) - 0.5;
			double wy = FbmFine(u * 2.0 + 8.0, v * 2.0 + 2.0, 67) - 0.5;
			double qu = u + wx * 0.55;
			double qv = v + wy * 0.55;
			double rr = Math.Sqrt(qu * qu + qv * qv);
			double n = FbmFine(u * 4.0 + wx * 3.0, v * 4.0 + wy * 3.0, 21);
			double rid = Ridged(u * 3.0 + wx * 2.0 + 4.0, v * 3.0 + wy * 2.0 + 9.0, 71);
			double core = Math.Exp(-rr * rr * 3.5);
			double density = Smooth(0.95, 0.3, rr) * (0.7 + 0.9 * (n - 0.5));
			double light = Clamp(0.12 + 0.75 * rid * (0.45 + 0.75 * core) + 0.35 * core - 0.35 * (0.6 - n));
			cr = light;
			cg = light;
			cb = light;
			ca = Smooth(0.12, 0.42, density) * Smooth(1.0, 0.85, r);
		});
	}

	public static void Smoke(string path)
	{
		Make(path, (double u, double v, double r, double angle, out double cr, out double cg, out double cb, out double ca) =>
		{
			double wx = FbmFine(u * 1.8 + 3.0, v * 1.8 + 7.0, 81) - 0.5;
			double wy = FbmFine(u * 1.8 + 6.0, v * 1.8 + 1.0, 87) - 0.5;
			double qu = u + wx * 0.6;
			double qv = v + wy * 0.6;
			double rr = Math.Sqrt(qu * qu + qv * qv);
			double n = FbmFine(u * 3.5 + wx * 2.5 + 7.0, v * 3.5 + wy * 2.5 + 1.0, 41);
			double fine = FbmFine(u * 9.0 + 2.0, v * 9.0 + 5.0, 47);
			double density = Smooth(1.0, 0.15, rr) * (0.55 + 1.0 * (n - 0.5) + 0.25 * (fine - 0.5));
			double shade = Clamp(0.6 + 0.3 * (-qv * 0.5 + 0.5) + 0.35 * (n - 0.5) + 0.1 * (fine - 0.5));
			cr = shade;
			cg = shade;
			cb = shade;
			ca = Smooth(0.08, 0.55, density) * Smooth(1.0, 0.8, r) * 0.95;
		});
	}

	public static void Ring(string path)
	{
		Make(path, (double u, double v, double r, double angle, out double cr, out double cg, out double cb, out double ca) =>
		{
			const double RADIUS = 0.82;
			double d = r - RADIUS;
			double w = d > 0.0 ? 0.035 : 0.16;
			double ring = Math.Exp(-(d * d) / (w * w));
			double n = 0.8 + 0.2 * AngleNoise(angle, 24.0, 5);
			cr = 1.0;
			cg = 1.0;
			cb = 1.0;
			ca = ring * n * Smooth(1.0, 0.95, r);
		});
	}

	public static void Scorch(string path)
	{
		Make(path, (double u, double v, double r, double angle, out double cr, out double cg, out double cb, out double ca) =>
		{
			double streak = AngleNoise(angle, 11.0, 31) * 0.7 + AngleNoise(angle, 29.0, 37) * 0.3;
			double edge = 0.62 + 0.33 * streak;
			double n = Fbm(u * 5.0 + 3.0, v * 5.0 + 9.0, 51);
			double mask = Smooth(edge, edge * 0.35, r + (n - 0.5) * 0.15);
			double center = Math.Exp(-r * r * 6.0);
			cr = 0.09 + 0.14 * (1.0 - center) + 0.05 * n;
			cg = 0.07 + 0.10 * (1.0 - center) + 0.04 * n;
			cb = 0.05 + 0.06 * (1.0 - center) + 0.03 * n;
			ca = mask * Clamp(0.65 + 0.35 * center + 0.2 * (n - 0.5));
		});
	}
}
'@

$root = Split-Path -Parent $PSScriptRoot
$srcDir = Join-Path $root "MaxData\textures\effects"
$outDir = Join-Path $root "Game\Assets\modelData"
$texconv = "C:\my\02_Git\01_k2Engine\GameTemplate\tools\3dsMaxScripts\texconv.exe"
New-Item -ItemType Directory -Force $srcDir | Out-Null

$items = @(
	@("FX_Fireball.png", "Fireball"),
	@("FX_Smoke.png", "Smoke"),
	@("FX_Ring.png", "Ring"),
	@("FX_Scorch.png", "Scorch")
)
foreach ($item in $items) {
	$path = Join-Path $srcDir $item[0]
	[ExplosionTextureMaker]::($item[1])($path)
	& $texconv -vflip -f BC7_UNORM -srgb -y -o $outDir $path | Out-Null
}
