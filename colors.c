#include <stdio.h>

int	create_trgb(int t, int r, int g, int b)
{
	return (t << 24 | r << 16 | g << 8 | b);
}

int	get_t(int trgb) { return ((trgb >> 24) & 0xFF); }
int	get_r(int trgb) { return ((trgb >> 16) & 0xFF); }
int	get_g(int trgb) { return ((trgb >> 8) & 0xFF); }
int	get_b(int trgb) { return (trgb & 0xFF); }

int main(void)
{
	int color = create_trgb(0, 255, 100, 50);

	printf("Color en HEX: 0x%X\n", color);
	printf("T: %d, R: %d, G: %d, B: %d\n",
		get_t(color), get_r(color), get_g(color), get_b(color));

	return 0;
}
my_mlx_pixel_put(&img, x, y, create_trgb(0, 234, 143, 0));
