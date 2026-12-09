#ifndef MIET_GRAPHS_H
#define MIET_GRAPHS_H

#include <stdint.h>
#include <stdbool.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Maximum number of data series in one graphs */
#define GRAPHS_MAX_SERIES 8

/* RGB565 color format */
typedef uint16_t graphs_color_t;

#define GRAPHS_RGB565(r, g, b) \
    ((uint16_t)((((r) & 0xF8) << 8) | (((g) & 0xFC) << 3) | ((b) >> 3)))

#define GRAPHS_BLACK   0x0000
#define GRAPHS_WHITE   0xFFFF
#define GRAPHS_RED     0xF800
#define GRAPHS_GREEN   0x07E0
#define GRAPHS_BLUE    0x001F
#define GRAPHS_YELLOW  0xFFE0
#define GRAPHS_CYAN    0x07FF
#define GRAPHS_MAGENTA 0xF81F
#define GRAPHS_GRAY    0x8410

/* Function return status */
typedef enum
{
    GRAPHS_OK = 0,
    GRAPHS_ERROR_NULL,
    GRAPHS_ERROR_INVALID_ARGUMENT,
    GRAPHS_ERROR_OUT_OF_RANGE,
    GRAPHS_ERROR_NO_DATA,
    GRAPHS_ERROR_BACKEND
} graphs_status_t;

/* Rectangle in screen coordinates */
typedef struct
{
    uint16_t x;
    uint16_t y;
    uint16_t width;
    uint16_t height;
} graphs_rect_t;

/* Axis configuration */
typedef struct
{
    float min;
    float max;
    bool auto_scale;
} graphs_axis_t;

/* One data series */
typedef struct
{
    const float *x_data;
    const float *y_data;

    uint32_t count;

    graphs_color_t color;
    bool visible;
} graphs_series_t;

/*
 * Graphics backend.
 *
 * All drawing coordinates are absolute screen coordinates.
 * user_data can hold a pointer to a display or another backend context.
 */
typedef struct
{
    void *user_data;

    void (*draw_line)(
        void *user_data,
        uint16_t x0, uint16_t y0,
        uint16_t x1, uint16_t y1,
        graphs_color_t color
    );

    void (*draw_rect)(
        void *user_data,
        uint16_t x, uint16_t y,
        uint16_t width, uint16_t height,
        graphs_color_t color
    );

    void (*fill_rect)(
        void *user_data,
        uint16_t x, uint16_t y,
        uint16_t width, uint16_t height,
        graphs_color_t color
    );

    void (*draw_circle)(
        void *user_data,
        uint16_t x, uint16_t y,
        uint8_t radius,
        graphs_color_t color
    );

    void (*draw_text)(
        void *user_data,
        uint16_t x, uint16_t y,
        const char *text,
        graphs_color_t foreground,
        graphs_color_t background,
        uint8_t scale
    );

} graphs_backend_t;

/* Main graphs object */
typedef struct
{
    /* Position and dimensions on the display */
    graphs_rect_t bounds;
    graphs_rect_t graph_area;

    /* Axes */
    graphs_axis_t x_axis;
    graphs_axis_t y_axis;

    /* Data */
    graphs_series_t series[GRAPHS_MAX_SERIES];
    uint8_t series_count;

    /* Graphics backend */
    graphs_backend_t backend;

    /* Appearance */
    graphs_color_t background_color;
    graphs_color_t grid_color;
    graphs_color_t axis_color;
    graphs_color_t text_color;

    /* Margins around the actual graphsting area */
    uint16_t margin_left;
    uint16_t margin_right;
    uint16_t margin_top;
    uint16_t margin_bottom;

    bool show_grid;
    bool show_axes;

} graphs_t;

/* Initialization */
graphs_status_t graphs_init(
    graphs_t *graphs,
    uint16_t x,
    uint16_t y,
    uint16_t width,
    uint16_t height
);

/* Graphics backend configuration */
graphs_status_t graphs_set_backend(
    graphs_t *graphs,
    const graphs_backend_t *backend
);

/* Data management */
graphs_status_t graphs_add_series(
    graphs_t *graphs,
    const float *x_data,
    const float *y_data,
    uint32_t count,
    graphs_color_t color
);

/* Axis configuration */
graphs_status_t graphs_set_axis_limits(
    graphs_t *graphs,
    float x_min,
    float x_max,
    float y_min,
    float y_max
);

graphs_status_t graphs_autoscale(graphs_t *graphs);

/* Coordinate transformation */
graphs_status_t graphs_transform_point(
    const graphs_t *graphs,
    float x,
    float y,
    uint16_t *screen_x,
    uint16_t *screen_y
);

/* Layout calculation */
graphs_status_t graphs_calculate_layout(graphs_t *graphs);

/* Rendering */
graphs_status_t graphs_draw(graphs_t *graphs);

#ifdef __cplusplus
}
#endif

#endif /* MIET_GRAPHS_H */
