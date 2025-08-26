/* #include <mlx.h>
#include <stdio.h>

typedef struct s_vars
{
	void	*mlx;
	void	*win;
}			t_vars;

int	key_hook(int keycod, t_vars *vars)
{
	printf("hello from key_hook\n");
	if (keycod == 65307) // ESC en Linux
        mlx_destroy_window(vars->mlx, vars->win);
	return (0);
}

int	main(void)
{
	t_vars	vars;

	vars.mlx = mlx_init();
	vars.win = mlx_new_window(vars.mlx, 640, 480, "Hello world");
	mlx_key_hook(vars.win, key_hook, &vars);
	mlx_loop(vars.mlx);
} */
#include <mlx.h>
#include <stdio.h>

typedef struct s_vars {
    void *mlx;
    void *win;
} t_vars;

// Función que se ejecuta al hacer clic
int mouse_hook(int button, int x, int y, t_vars *vars)
{
    printf("Mouse button %d pressed at (%d, %d)\n", button, x, y);
    return (0);
}

int main(void)
{
    t_vars vars;

    vars.mlx = mlx_init();
    vars.win = mlx_new_window(vars.mlx, 640, 480, "Mouse Events");

    // Conecta eventos del ratón
    mlx_mouse_hook(vars.win, mouse_hook, &vars);

    mlx_loop(vars.mlx);
}
