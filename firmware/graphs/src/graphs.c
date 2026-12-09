#include <stddef.h>
#include <stdio.h>
#include <math.h>
#include "graphs.h"

/* Default graph margins */
#define GRAPHS_DEFAULT_MARGIN_LEFT    40
#define GRAPHS_DEFAULT_MARGIN_RIGHT   10
#define GRAPHS_DEFAULT_MARGIN_TOP     10
#define GRAPHS_DEFAULT_MARGIN_BOTTOM  30


graphs_status_t graphs_calculate_layout(graphs_t *graphs)
{
    uint32_t horizontal_margin;
    uint32_t vertical_margin;

    uint32_t area_x;
    uint32_t area_y;

    if (graphs == NULL)
    {
        return GRAPHS_ERROR_NULL;
    }

    horizontal_margin =
        (uint32_t)graphs->margin_left + graphs->margin_right;

    vertical_margin =
        (uint32_t)graphs->margin_top + graphs->margin_bottom;

    /* Margins must not consume the entire graph */
    if (horizontal_margin >= graphs->bounds.width ||
        vertical_margin >= graphs->bounds.height)
    {
        return GRAPHS_ERROR_INVALID_ARGUMENT;
    }

    area_x = (uint32_t)graphs->bounds.x + graphs->margin_left;
    area_y = (uint32_t)graphs->bounds.y + graphs->margin_top;

    if (area_x > UINT16_MAX || area_y > UINT16_MAX)
    {
        return GRAPHS_ERROR_OUT_OF_RANGE;
    }

    graphs->graph_area.x = (uint16_t)area_x;
    graphs->graph_area.y = (uint16_t)area_y;

    graphs->graph_area.width =
        graphs->bounds.width - (uint16_t)horizontal_margin;

    graphs->graph_area.height =
        graphs->bounds.height - (uint16_t)vertical_margin;

    return GRAPHS_OK;
}


graphs_status_t graphs_init(
    graphs_t *graphs,
    uint16_t x,
    uint16_t y,
    uint16_t width,
    uint16_t height)
{
    graphs_status_t status;

    if (graphs == NULL)
    {
        return GRAPHS_ERROR_NULL;
    }

    if (width == 0 || height == 0)
    {
        return GRAPHS_ERROR_INVALID_ARGUMENT;
    }

    if ((uint32_t)x + width > (uint32_t)UINT16_MAX + 1U ||
        (uint32_t)y + height > (uint32_t)UINT16_MAX + 1U)
    {
        return GRAPHS_ERROR_OUT_OF_RANGE;
    }

    /* Reset the entire graph object */
    *graphs = (graphs_t){0};

    /* Graph position and dimensions */
    graphs->bounds.x = x;
    graphs->bounds.y = y;
    graphs->bounds.width = width;
    graphs->bounds.height = height;

    /* Default axis ranges */
    graphs->x_axis.min = 0.0f;
    graphs->x_axis.max = 1.0f;
    graphs->x_axis.auto_scale = true;

    graphs->y_axis.min = 0.0f;
    graphs->y_axis.max = 1.0f;
    graphs->y_axis.auto_scale = true;

    /* Default margins */
    graphs->margin_left = GRAPHS_DEFAULT_MARGIN_LEFT;
    graphs->margin_right = GRAPHS_DEFAULT_MARGIN_RIGHT;
    graphs->margin_top = GRAPHS_DEFAULT_MARGIN_TOP;
    graphs->margin_bottom = GRAPHS_DEFAULT_MARGIN_BOTTOM;

    /* Default appearance */
    graphs->background_color = GRAPHS_WHITE;
    graphs->grid_color = GRAPHS_GRAY;
    graphs->axis_color = GRAPHS_BLACK;
    graphs->text_color = GRAPHS_BLACK;

    graphs->show_grid = true;
    graphs->show_axes = true;

    status = graphs_calculate_layout(graphs);

    return status;
}


graphs_status_t graphs_set_backend(
    graphs_t *graphs,
    const graphs_backend_t *backend)
{
    if (graphs == NULL || backend == NULL)
    {
        return GRAPHS_ERROR_NULL;
    }

    /*
     * All drawing operations are required.
     * Reject incomplete backends.
     */
    if (backend->draw_line == NULL ||
        backend->draw_rect == NULL ||
        backend->fill_rect == NULL ||
        backend->draw_circle == NULL ||
        backend->draw_text == NULL)
    {
        return GRAPHS_ERROR_BACKEND;
    }

    graphs->backend = *backend;

    return GRAPHS_OK;
}


graphs_status_t graphs_add_series(
    graphs_t *graphs,
    const float *x_data,
    const float *y_data,
    uint32_t count,
    graphs_color_t color)
{
    graphs_series_t *series;

    if (graphs == NULL || x_data == NULL || y_data == NULL)
    {
        return GRAPHS_ERROR_NULL;
    }

    if (count < 2)
    {
        return GRAPHS_ERROR_INVALID_ARGUMENT;
    }

    if (graphs->series_count >= GRAPHS_MAX_SERIES)
    {
        return GRAPHS_ERROR_OUT_OF_RANGE;
    }

    series = &graphs->series[graphs->series_count];

    series->x_data = x_data;
    series->y_data = y_data;
    series->count = count;
    series->color = color;
    series->visible = true;

    graphs->series_count++;

    return GRAPHS_OK;
}



graphs_status_t graphs_autoscale(graphs_t *graphs)
{
    float x_min = INFINITY;
    float x_max = -INFINITY;
    float y_min = INFINITY;
    float y_max = -INFINITY;

    bool valid_x = false;
    bool valid_y = false;

    if (graphs == NULL)
    {
        return GRAPHS_ERROR_NULL;
    }

    if (graphs->series_count > GRAPHS_MAX_SERIES)
    {
        return GRAPHS_ERROR_INVALID_ARGUMENT;
    }

    for (uint8_t s = 0; s < graphs->series_count; s++)
    {
        const graphs_series_t *series = &graphs->series[s];

        if (!series->visible ||
            series->x_data == NULL ||
            series->y_data == NULL)
        {
            continue;
        }

        for (uint32_t i = 0; i < series->count; i++)
        {
            float x = series->x_data[i];
            float y = series->y_data[i];

            if (isfinite(x))
            {
                if (x < x_min) x_min = x;
                if (x > x_max) x_max = x;

                valid_x = true;
            }

            if (isfinite(y))
            {
                if (y < y_min) y_min = y;
                if (y > y_max) y_max = y;

                valid_y = true;
            }
        }
    }

    /* Check only axes that require automatic scaling */
    if ((graphs->x_axis.auto_scale && !valid_x) ||
        (graphs->y_axis.auto_scale && !valid_y))
    {
        return GRAPHS_ERROR_NO_DATA;
    }

    if (graphs->x_axis.auto_scale)
    {
        if (x_min == x_max)
        {
            x_min -= 1.0f;
            x_max += 1.0f;
        }

        graphs->x_axis.min = x_min;
        graphs->x_axis.max = x_max;
    }

    if (graphs->y_axis.auto_scale)
    {
        if (y_min == y_max)
        {
            y_min -= 1.0f;
            y_max += 1.0f;
        }

        graphs->y_axis.min = y_min;
        graphs->y_axis.max = y_max;
    }

    return GRAPHS_OK;
}


graphs_status_t graphs_transform_point(const graphs_t *graphs,
                                       float x,
                                       float y,
                                       uint16_t *screen_x,
                                       uint16_t *screen_y)
{
    double x_ratio;
    double y_ratio;

    double pixel_x;
    double pixel_y;

    if (graphs == NULL || screen_x == NULL || screen_y == NULL)
    {
        return GRAPHS_ERROR_NULL;
    }

    /* Validate input coordinates */
    if (!isfinite(x) || !isfinite(y))
    {
        return GRAPHS_ERROR_INVALID_ARGUMENT;
    }

    /* Validate axis ranges */
    if (!isfinite(graphs->x_axis.min) ||
        !isfinite(graphs->x_axis.max) ||
        !isfinite(graphs->y_axis.min) ||
        !isfinite(graphs->y_axis.max) ||
        graphs->x_axis.min >= graphs->x_axis.max ||
        graphs->y_axis.min >= graphs->y_axis.max)
    {
        return GRAPHS_ERROR_INVALID_ARGUMENT;
    }

    /* Validate graph area */
    if (graphs->graph_area.width == 0 ||
        graphs->graph_area.height == 0)
    {
        return GRAPHS_ERROR_INVALID_ARGUMENT;
    }

    /* Check coordinate boundaries */
    if (x < graphs->x_axis.min || x > graphs->x_axis.max ||
        y < graphs->y_axis.min || y > graphs->y_axis.max)
    {
        return GRAPHS_ERROR_OUT_OF_RANGE;
    }

    /* Normalize coordinates to [0.0, 1.0] */
    x_ratio = ((double)x - graphs->x_axis.min) /
              ((double)graphs->x_axis.max - graphs->x_axis.min);

    y_ratio = ((double)y - graphs->y_axis.min) /
              ((double)graphs->y_axis.max - graphs->y_axis.min);

    /* Convert normalized coordinates to screen coordinates */
    pixel_x = graphs->graph_area.x +
              x_ratio * (graphs->graph_area.width - 1);

    pixel_y = graphs->graph_area.y +
              (1.0 - y_ratio) * (graphs->graph_area.height - 1);

    /* Round to nearest pixel */
    *screen_x = (uint16_t)(pixel_x + 0.5);
    *screen_y = (uint16_t)(pixel_y + 0.5);

    return GRAPHS_OK;
}


graphs_status_t graphs_set_axis_limits(graphs_t *graphs,
                                        float x_min,
                                        float x_max,
                                        float y_min,
                                        float y_max)
{
    if (graphs == NULL)
    {
        return GRAPHS_ERROR_NULL;
    }

    /* Validate axis limits */
    if (!isfinite(x_min) || !isfinite(x_max) ||
        !isfinite(y_min) || !isfinite(y_max))
    {
        return GRAPHS_ERROR_INVALID_ARGUMENT;
    }

    if (x_min >= x_max || y_min >= y_max)
    {
        return GRAPHS_ERROR_INVALID_ARGUMENT;
    }

    /* Set X axis limits */
    graphs->x_axis.min = x_min;
    graphs->x_axis.max = x_max;
    graphs->x_axis.auto_scale = false;

    /* Set Y axis limits */
    graphs->y_axis.min = y_min;
    graphs->y_axis.max = y_max;
    graphs->y_axis.auto_scale = false;

    return GRAPHS_OK;
}


graphs_status_t graphs_draw(graphs_t *graphs)
{
    graphs_status_t status;

    uint16_t x0, y0;
    uint16_t x1, y1;

    char label[16];

    const uint8_t divisions = 5;

    if (graphs == NULL)
    {
        return GRAPHS_ERROR_NULL;
    }

    /* Check backend */
    if (graphs->backend.draw_line == NULL ||
        graphs->backend.fill_rect == NULL ||
        graphs->backend.draw_text == NULL)
    {
        return GRAPHS_ERROR_BACKEND;
    }

    /* Validate layout */
    status = graphs_calculate_layout(graphs);

    if (status != GRAPHS_OK)
    {
        return status;
    }

    /* Automatically scale axes when enabled */
    if (graphs->series_count > 0 &&
        (graphs->x_axis.auto_scale || graphs->y_axis.auto_scale))
    {
        status = graphs_autoscale(graphs);

        if (status != GRAPHS_OK)
        {
            return status;
        }
    }

    /* Validate axis ranges */
    if (!isfinite(graphs->x_axis.min) ||
        !isfinite(graphs->x_axis.max) ||
        !isfinite(graphs->y_axis.min) ||
        !isfinite(graphs->y_axis.max) ||
        graphs->x_axis.min >= graphs->x_axis.max ||
        graphs->y_axis.min >= graphs->y_axis.max)
    {
        return GRAPHS_ERROR_INVALID_ARGUMENT;
    }

    /* Draw background */
    graphs->backend.fill_rect(
        graphs->backend.user_data,
        graphs->bounds.x,
        graphs->bounds.y,
        graphs->bounds.width,
        graphs->bounds.height,
        graphs->background_color
    );

    /*
     * Draw grid and axis labels
     */
    if (graphs->show_grid)
    {
        for (uint8_t i = 0; i <= divisions; i++)
        {
            float ratio = (float)i / divisions;

            /* Vertical grid line */
            x0 = graphs->graph_area.x +
                 (uint16_t)(ratio * (graphs->graph_area.width - 1));

            graphs->backend.draw_line(
                graphs->backend.user_data,
                x0,
                graphs->graph_area.y,
                x0,
                graphs->graph_area.y + graphs->graph_area.height - 1,
                graphs->grid_color
            );

            /* Horizontal grid line */
            y0 = graphs->graph_area.y +
                 (uint16_t)((1.0f - ratio) *
                 (graphs->graph_area.height - 1));

            graphs->backend.draw_line(
                graphs->backend.user_data,
                graphs->graph_area.x,
                y0,
                graphs->graph_area.x + graphs->graph_area.width - 1,
                y0,
                graphs->grid_color
            );

            /* X axis label */
            float x_value = graphs->x_axis.min +
                ratio * (graphs->x_axis.max - graphs->x_axis.min);

            snprintf(label, sizeof(label), "%.2g", (double)x_value);

            graphs->backend.draw_text(
                graphs->backend.user_data,
                x0,
                graphs->graph_area.y + graphs->graph_area.height + 2,
                label,
                graphs->text_color,
                graphs->background_color,
                1
            );

            /* Y axis label */
            float y_value = graphs->y_axis.min +
                ratio * (graphs->y_axis.max - graphs->y_axis.min);

            snprintf(label, sizeof(label), "%.2g", (double)y_value);

            graphs->backend.draw_text(
                graphs->backend.user_data,
                graphs->bounds.x,
                y0,
                label,
                graphs->text_color,
                graphs->background_color,
                1
            );
        }
    }

    /*
     * Draw coordinate axes
     */
    if (graphs->show_axes)
    {
        /* X axis */
        graphs->backend.draw_line(
            graphs->backend.user_data,
            graphs->graph_area.x,
            graphs->graph_area.y + graphs->graph_area.height - 1,
            graphs->graph_area.x + graphs->graph_area.width - 1,
            graphs->graph_area.y + graphs->graph_area.height - 1,
            graphs->axis_color
        );

        /* Y axis */
        graphs->backend.draw_line(
            graphs->backend.user_data,
            graphs->graph_area.x,
            graphs->graph_area.y,
            graphs->graph_area.x,
            graphs->graph_area.y + graphs->graph_area.height - 1,
            graphs->axis_color
        );
    }

    /*
     * Draw data series
     */
    for (uint8_t s = 0; s < graphs->series_count; s++)
    {
        const graphs_series_t *series = &graphs->series[s];

        if (!series->visible ||
            series->x_data == NULL ||
            series->y_data == NULL ||
            series->count < 2)
        {
            continue;
        }

        for (uint32_t i = 1; i < series->count; i++)
        {
            /* Transform previous point */
            status = graphs_transform_point(
                graphs,
                series->x_data[i - 1],
                series->y_data[i - 1],
                &x0,
                &y0
            );

            if (status != GRAPHS_OK)
            {
                continue;
            }

            /* Transform current point */
            status = graphs_transform_point(
                graphs,
                series->x_data[i],
                series->y_data[i],
                &x1,
                &y1
            );

            if (status != GRAPHS_OK)
            {
                continue;
            }

            /* Draw line segment */
            graphs->backend.draw_line(
                graphs->backend.user_data,
                x0, y0,
                x1, y1,
                series->color
            );
        }
    }

    return GRAPHS_OK;
}
