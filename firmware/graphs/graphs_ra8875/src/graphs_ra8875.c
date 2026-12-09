
#include "graphs_ra8875.h"
#include "ra8875.h"

/* Draw line wrapper */
static void graphs_ra8875_draw_line(
    void *user_data,
    uint16_t x0,
    uint16_t y0,
    uint16_t x1,
    uint16_t y1,
    graphs_color_t color)
{
    (void)user_data;

    ra8875_draw_line(x0, y0, x1, y1, color);
}

/* Draw rectangle wrapper */
static void graphs_ra8875_draw_rect(
    void *user_data,
    uint16_t x,
    uint16_t y,
    uint16_t width,
    uint16_t height,
    graphs_color_t color)
{
    (void)user_data;

    ra8875_draw_rect(x, y, width, height, color);
}

/* Fill rectangle wrapper */
static void graphs_ra8875_fill_rect(
    void *user_data,
    uint16_t x,
    uint16_t y,
    uint16_t width,
    uint16_t height,
    graphs_color_t color)
{
    (void)user_data;

    ra8875_fill_rect(x, y, width, height, color);
}

/* Draw circle wrapper */
static void graphs_ra8875_draw_circle(
    void *user_data,
    uint16_t x,
    uint16_t y,
    uint8_t radius,
    graphs_color_t color)
{
    (void)user_data;

    ra8875_draw_circle(x, y, radius, color);
}

/* Draw text wrapper */
static void graphs_ra8875_draw_text(
    void *user_data,
    uint16_t x,
    uint16_t y,
    const char *text,
    graphs_color_t foreground,
    graphs_color_t background,
    uint8_t scale)
{
    (void)user_data;

    ra8875_draw_text(
        x,
        y,
        text,
        foreground,
        background,
        scale
    );
}

/* Initialize RA8875 backend */
graphs_status_t graphs_ra8875_init_backend(graphs_backend_t *backend)
{
    if (backend == NULL)
    {
        return GRAPHS_ERROR_NULL;
    }

    backend->user_data = NULL;

    backend->draw_line = graphs_ra8875_draw_line;
    backend->draw_rect = graphs_ra8875_draw_rect;
    backend->fill_rect = graphs_ra8875_fill_rect;
    backend->draw_circle = graphs_ra8875_draw_circle;
    backend->draw_text = graphs_ra8875_draw_text;

    return GRAPHS_OK;
}
