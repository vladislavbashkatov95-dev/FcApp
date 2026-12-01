#ifndef _FCGAME_PERLINENOISE_H_
#define _FCGAME_PERLINENOISE_H_

static uint8_t FcGame_PerlinNoise_table[512];

#define FcGame_LERP(a, b, t) (a + (b - a) * t)

FCDEF void reseed(uint32_t seed)
{
	for (size_t i = 0; i < 256; ++i)
	{
		FcGame_PerlinNoise_table[i] = i;
	}
	
	//shuffle(std::begin(p), std::begin(p) + 256, std::default_random_engine(seed));

	for (size_t i = 0; i < 256; ++i)
	{
		FcGame_PerlinNoise_table[256 + i] = FcGame_PerlinNoise_table[i];
	}
}

FCDEF double Grad(uint8_t hash, double x, double y, double z)
{
	const uint8_t h = hash & 15;
	const double u = h < 8 ? x : y;
	const double v = h < 4 ? y : h == 12 || h == 14 ? x : z;
	return ((h & 1) == 0 ? u : -u) + ((h & 2) == 0 ? v : -v);
}

FCDEF double Fade(double t)
{
	return t * t * t * (t * (t * 6 - 15) + 10);
}

FCDEF double rawnoise(int n) {
	n = (n << 13) ^ n;
	return (1.0 - ((n * (n * n * 15731 + 789221) + 1376312589) & 0x7fffffff) / 1073741824.0);
}


FCDEF double noise2d(int x, int y, int octave, int seed) {
	return rawnoise(x * 1619 + y * 31337 + octave * 3463 + seed * 13397);
}

FCDEF double noise3D(double x, double y, double z)
{
	int32_t X = (int32_t)(floor(x)) & 255;
	int32_t Y = (int32_t)(floor(y)) & 255;
	int32_t Z = (int32_t)(floor(z)) & 255;

	x -= floor(x);
	y -= floor(y);
	z -= floor(z);

	double u = Fade(x);
	double v = Fade(y);
	double w = Fade(z);

	int32_t A = FcGame_PerlinNoise_table[X] + Y, AA = FcGame_PerlinNoise_table[A] + Z, AB = FcGame_PerlinNoise_table[A + 1] + Z;
	int32_t B = FcGame_PerlinNoise_table[X + 1] + Y, BA = FcGame_PerlinNoise_table[B] + Z, BB = FcGame_PerlinNoise_table[B + 1] + Z;

	return FcGame_LERP(w, FcGame_LERP(v, FcGame_LERP(u, Grad(FcGame_PerlinNoise_table[AA], x, y, z),
		Grad(FcGame_PerlinNoise_table[BA], x - 1, y, z)),
		FcGame_LERP(u, Grad(FcGame_PerlinNoise_table[AB], x, y - 1, z),
			Grad(FcGame_PerlinNoise_table[BB], x - 1, y - 1, z))),
		FcGame_LERP(v, FcGame_LERP(u, Grad(FcGame_PerlinNoise_table[AA + 1], x, y, z - 1),
			Grad(FcGame_PerlinNoise_table[BA + 1], x - 1, y, z - 1)),
			FcGame_LERP(u, Grad(FcGame_PerlinNoise_table[AB + 1], x, y - 1, z - 1),
				Grad(FcGame_PerlinNoise_table[BB + 1], x - 1, y - 1, z - 1))));
}

FCDEF double FcGame_PerlinNoise(double x, double y, double gain, int octaves, int hgrid, int seed) {
	int i;
	double total = 0.0f;
	double frequency = 1.0f / (double)hgrid;
	double amplitude = gain;
	double lacunarity = 2.0;

	for (i = 0; i < octaves; i++)
	{
		total += noise2d((double)x * frequency, (double)y * frequency, i, seed) * amplitude;
		frequency *= lacunarity;
		amplitude *= gain;
	}

	return (total);
}



#endif //_FCGAME_PERLINENOISE_H_