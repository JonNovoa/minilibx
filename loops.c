/* #include <mlx.h>
#include <stdio.h>

typedef struct s_vars {
    void *mlx;
    void *win;
    int frame;
} t_vars;

int render_next_frame(t_vars *vars)
{
    vars->frame++;
    printf("Frame: %d\n", vars->frame);
    // Aquí podrías dibujar o actualizar tu imagen
    return (0);
}

int main(void)
{
    t_vars vars;

    vars.mlx = mlx_init();
    vars.win = mlx_new_window(vars.mlx, 640, 480, "Loop Hook Example");
    vars.frame = 0;

    // Se llamará continuamente a render_next_frame
    mlx_loop_hook(vars.mlx, render_next_frame, &vars);

    mlx_loop(vars.mlx);
} */
#include <mlx.h>
#include <stdio.h>

/* mlx → conexión a MiniLibX (lo devuelve mlx_init()).

win → la ventana creada con mlx_new_window().

img → imagen donde dibujamos (para luego mostrar en la ventana).

addr, bpp, line_length, endian → datos internos de la imagen para poder modificar píxeles.

x, y → posición del cuadrado que vamos a mover. */

typedef struct s_vars {
    void    *mlx;
    void    *win;
    void    *img;
    char    *addr;
    int     bpp;
    int     line_length;
    int     endian;
    int     x;      // posición del cuadrado
    int     y;
} t_vars;

// Dibuja un píxel en la imagen
/* Calcula la dirección exacta del píxel (x, y) en la imagen.

Pone el color que le pasamos (rojo, negro, etc.). */
void my_mlx_pixel_put(t_vars *vars, int x, int y, int color)
{
    char *dst;

    dst = vars->addr + (y * vars->line_length + x * (vars->bpp / 8));
    *(unsigned int*)dst = color;
}

// Dibuja un cuadrado de 20x20
/* Recorre un área de 20×20 píxeles.

Llama a my_mlx_pixel_put para cada píxel.

El cuadrado se dibuja en (vars->x, vars->y) y siempre es rojo (0x00FF0000). */
void draw_square(t_vars *vars)
{
    int i, j;
    for (j = 0; j < 20; j++)
    {
        for (i = 0; i < 20; i++)
        {
            my_mlx_pixel_put(vars, vars->x + i, vars->y + j, 0x00FF0000); // rojo
        }
    }
}

// Se llama cada frame
/* Cada frame limpia la imagen (fondo negro).

Dibuja el cuadrado en su posición actual.

Actualiza la ventana con la nueva imagen. */
int render_next_frame(t_vars *vars)
{
    int x, y;

    // Limpiar la ventana (fondo negro)
    for (y = 0; y < 480; y++)
        for (x = 0; x < 640; x++)
            my_mlx_pixel_put(vars, x, y, 0x00000000);

    // Dibujar cuadrado
    draw_square(vars);

    // Mostrar imagen en la ventana
    mlx_put_image_to_window(vars->mlx, vars->win, vars->img, 0, 0);

    return 0;
}

// Teclado: mover cuadrado
/* Mueve el cuadrado según la tecla pulsada.

ESC cierra la ventana. */
int key_hook(int keycode, t_vars *vars)
{
    if (keycode == 65307) // ESC
        mlx_destroy_window(vars->mlx, vars->win);
    if (keycode == 65361) // IZQ
        vars->x -= 5;
    if (keycode == 65363) // DER
        vars->x += 5;
    if (keycode == 65362) // ARR
        vars->y -= 5;
    if (keycode == 65364) // ABA
        vars->y += 5;
    return 0;
}

// Ratón: imprimir clic
/* Imprime en consola qué botón pulsaste y dónde.

Solo sirve para ver qué clic hiciste, no mueve nada todavía. */
int mouse_hook(int button, int x, int y, t_vars *vars)
{
    printf("Mouse button %d at (%d, %d)\n", button, x, y);
    return 0;
}
/* Inicializa MiniLibX y crea la ventana.

Crea una imagen donde dibujar.

Conecta loop_hook, teclado y ratón.

Entra en el bucle principal (mlx_loop) que mantiene todo activo. */
int main(void)
{
    t_vars vars;

    vars.mlx = mlx_init();
    vars.win = mlx_new_window(vars.mlx, 640, 480, "Move Square Demo");
    vars.img = mlx_new_image(vars.mlx, 640, 480);
    vars.addr = mlx_get_data_addr(vars.img, &vars.bpp, &vars.line_length, &vars.endian);
    vars.x = 320;
    vars.y = 240;

    mlx_loop_hook(vars.mlx, render_next_frame, &vars);
    mlx_key_hook(vars.win, key_hook, &vars);
    mlx_mouse_hook(vars.win, mouse_hook, &vars);

    mlx_loop(vars.mlx);
}
