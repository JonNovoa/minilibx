/* #include <mlx.h>

typedef struct s_data
{
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
}			t_data;

void	my_mlx_pixel_put(t_data *data, int x, int y, int color)
{
	char	*dst;

	dst = data->addr + (y * data->line_length + x * (data->bits_per_pixel / 8));
	*(unsigned int*)dst = color;
}

int	main(void)
{
	void	*mlx;
	t_data	img;
	void	*mlx_win;

	mlx = mlx_init();
	img.img = mlx_new_image(mlx, 1920, 1080);
	mlx_win = mlx_new_window(mlx, 1920, 1080, "Hello world!");

	img.addr = mlx_get_data_addr(img.img, &img.bits_per_pixel, &img.line_length, &img.endian);
	my_mlx_pixel_put(&img, 5, 5, 0x00FF0000);
	mlx_put_image_to_window(mlx, mlx_win, img.img, 0, 0);
	mlx_loop(mlx);
	return (0);
}
 */
#include <mlx.h>
#include <stdlib.h>

typedef struct s_data
{
    void    *img;
    char    *addr;
    int     bits_per_pixel;
    int     line_length;
    int     endian;
}               t_data;

// Pinta un pixel en la imagen
void my_mlx_pixel_put(t_data *data, int x, int y, int color)
{
    char    *dst;

    dst = data->addr + (y * data->line_length + x * (data->bits_per_pixel / 8));
    *(unsigned int*)dst = color;
}

int main(void)
{
    void    *mlx;
    void    *mlx_win;
    t_data  img;
    int     x, y;

    // Inicializar MLX
    mlx = mlx_init();
    if (!mlx)
        return (1);

    // Crear ventana
    mlx_win = mlx_new_window(mlx, 800, 600, "MiniLibX Demo");

    // Crear imagen
    img.img = mlx_new_image(mlx, 800, 600);
    img.addr = mlx_get_data_addr(img.img,
                                 &img.bits_per_pixel,
                                 &img.line_length,
                                 &img.endian);

    // Pintar fondo azul
    for (y = 0; y < 600; y++)
    {
        for (x = 0; x < 800; x++)
            my_mlx_pixel_put(&img, x, y, 0x000000FF); // azul
    }

    // Dibujar un cuadrado rojo en el centro (50x50)
    for (y = 275; y < 325; y++)
    {
        for (x = 375; x < 425; x++)
            my_mlx_pixel_put(&img, x, y, 0x00FF0000); // rojo
    }

    // Mostrar imagen en ventana
    mlx_put_image_to_window(mlx, mlx_win, img.img, 0, 0);

    // Mantener ventana abierta
    mlx_loop(mlx);

    return (0);
}
