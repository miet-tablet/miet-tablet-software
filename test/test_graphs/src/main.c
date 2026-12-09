#include <math.h>
#include <stdint.h>

#include "stm32h7xx_hal.h"

#include "clock_config.h"
#include "mpu_config.h"
#include "ra8875.h"

#include "graphs.h"
#include "graphs_ra8875.h"

#define SCREEN_WIDTH  800
#define SCREEN_HEIGHT 480

#define GRAPH_X       20
#define GRAPH_Y       45
#define GRAPH_WIDTH   760
#define GRAPH_HEIGHT  400

#define PAGE_DELAY_MS 5000

static graphs_t graph;
static graphs_backend_t backend;

static uint32_t test_failures = 0;

/* -------------------------------------------------- */
/* Test helpers                                       */
/* -------------------------------------------------- */

static void check_result(uint8_t condition)
{
    if (!condition)
    {
        test_failures++;
    }
}

static void draw_title(const char *title)
{
    ra8875_fill_screen(GRAPHS_WHITE);

    ra8875_draw_text(
        20, 10,
        title,
        GRAPHS_BLACK,
        GRAPHS_WHITE,
        1
    );
}

static void graph_begin(void)
{
    graphs_init(
        &graph,
        GRAPH_X,
        GRAPH_Y,
        GRAPH_WIDTH,
        GRAPH_HEIGHT
    );

    graphs_set_backend(&graph, &backend);
}

static void graph_show(void)
{
    graphs_draw(&graph);
}

/* -------------------------------------------------- */
/* Page 1: Multiple series and autoscale              */
/* -------------------------------------------------- */

static const float series1_x[] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10
};

static const float series1_y[] = {
    0, 0.84f, 0.91f, 0.14f, -0.76f,
    -0.96f, -0.28f, 0.66f, 0.99f,
    0.41f, -0.54f
};

static const float series2_y[] = {
    0, 1.68f, 1.82f, 0.28f, -1.52f,
    -1.92f, -0.56f, 1.32f, 1.98f,
    0.82f, -1.08f
};

static const float series3_y[] = {
    0, 0.5f, 1.0f, 1.5f, 2.0f,
    1.5f, 1.0f, 0.5f, 0, -0.5f, -1.0f
};

static void page_multiple_series(void)
{
    draw_title("PAGE 1: MULTIPLE SERIES / AUTOSCALE");

    graph_begin();

    graphs_add_series(&graph, series1_x, series1_y, 11, GRAPHS_RED);
    graphs_add_series(&graph, series1_x, series2_y, 11, GRAPHS_BLUE);
    graphs_add_series(&graph, series1_x, series3_y, 11, GRAPHS_GREEN);

    graph_show();
}

/* -------------------------------------------------- */
/* Page 2: Manual axis limits                         */
/* -------------------------------------------------- */

static const float x2[] = {
    -2, -1, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12
};

static const float y4[] = {
    0, 1, 2, 3, 4, 3, 2, 1, 0, -1, -2, -3, -4, -3, -2
};

static void page_manual_limits(void)
{
    draw_title("PAGE 2: MANUAL AXIS LIMITS");

    graph_begin();

    graphs_set_axis_limits(
        &graph,
        0.0f, 10.0f,
        -5.0f, 5.0f
    );

    graphs_add_series(
        &graph,
        x2,
        y4,
        15,
        GRAPHS_MAGENTA
    );

    graph_show();
}

/* -------------------------------------------------- */
/* Page 3: NaN and Inf                                 */
/* -------------------------------------------------- */

static const float x3[] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8
};

static const float y5[] = {
    -2, -1, NAN, 1, 2, INFINITY, 0, 1, 2
};

static void page_invalid_values(void)
{
    draw_title("PAGE 3: NaN / Inf");

    graph_begin();

    graphs_add_series(
        &graph,
        x3,
        y5,
        9,
        GRAPHS_RED
    );

    graph_show();
}

/* -------------------------------------------------- */
/* Page 4: Constant values                             */
/* -------------------------------------------------- */

static const float x4[] = {
    0, 1, 2, 3, 4, 5, 6, 7
};

static const float y6[] = {
    5, 5, 5, 5, 5, 5, 5, 5
};

static void page_constant_values(void)
{
    draw_title("PAGE 4: CONSTANT VALUES / AUTOSCALE");

    graph_begin();

    graphs_add_series(
        &graph,
        x4,
        y6,
        8,
        GRAPHS_BLUE
    );

    graph_show();
}

/* -------------------------------------------------- */
/* Page 5: Maximum number of series                    */
/* -------------------------------------------------- */

static const float x5[] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8
};

static const float y7[] = {
    0, 1, 2, 3, 4, 5, 6, 7, 8
};

static const float y8[] = {
    8, 7, 6, 5, 4, 3, 2, 1, 0
};

static const float y9[] = {
    0, 2, 4, 6, 8, 6, 4, 2, 0
};

static const float y10[] = {
    0, -2, -4, -6, -8, -6, -4, -2, 0
};

static const float y11[] = {
    0, 1, 0, -1, 0, 1, 0, -1, 0
};

static const float y12[] = {
    0, 3, 0, -3, 0, 3, 0, -3, 0
};

static const float y13[] = {
    0, 4, 2, 0, -2, -4, -2, 0, 2
};

static const float y14[] = {
    0, -4, -2, 0, 2, 4, 2, 0, -2
};

static void page_max_series(void)
{
    graphs_status_t status;

    draw_title("PAGE 5: MAXIMUM SERIES");

    graph_begin();

    graphs_add_series(&graph, x5, y7, 9, GRAPHS_RED);
    graphs_add_series(&graph, x5, y8, 9, GRAPHS_BLUE);
    graphs_add_series(&graph, x5, y9, 9, GRAPHS_GREEN);
    graphs_add_series(&graph, x5, y10, 9, GRAPHS_MAGENTA);
    graphs_add_series(&graph, x5, y11, 9, GRAPHS_CYAN);
    graphs_add_series(&graph, x5, y12, 9, GRAPHS_YELLOW);
    graphs_add_series(&graph, x5, y13, 9, GRAPHS_GRAY);
    graphs_add_series(&graph, x5, y14, 9, GRAPHS_BLACK);

    /* Ninth series must be rejected. */
    status = graphs_add_series(
        &graph,
        x5,
        y7,
        9,
        GRAPHS_RED
    );

    check_result(status == GRAPHS_ERROR_OUT_OF_RANGE);
    check_result(graph.series_count == GRAPHS_MAX_SERIES);

    graph_show();
}

/* -------------------------------------------------- */
/* API validation tests                                */
/* -------------------------------------------------- */

static void run_api_tests(void)
{
    graphs_t test_graph;
    graphs_backend_t invalid_backend = {0};

    uint16_t screen_x;
    uint16_t screen_y;

    graphs_status_t status;

    check_result(
        graphs_init(NULL, 0, 0, 100, 100)
        == GRAPHS_ERROR_NULL
    );

    check_result(
        graphs_init(&test_graph, 0, 0, 0, 100)
        == GRAPHS_ERROR_INVALID_ARGUMENT
    );

    check_result(
        graphs_init(&test_graph, 0, 0, 100, 100)
        == GRAPHS_OK
    );

    check_result(
        graphs_set_backend(&test_graph, &invalid_backend)
        == GRAPHS_ERROR_BACKEND
    );

    check_result(
        graphs_set_backend(&test_graph, &backend)
        == GRAPHS_OK
    );

    check_result(
        graphs_autoscale(&test_graph)
        == GRAPHS_ERROR_NO_DATA
    );

    check_result(
        graphs_add_series(
            &test_graph,
            series1_x,
            series1_y,
            1,
            GRAPHS_RED
        )
        == GRAPHS_ERROR_INVALID_ARGUMENT
    );

    check_result(
        graphs_set_axis_limits(
            &test_graph,
            10, 0, -1, 1
        )
        == GRAPHS_ERROR_INVALID_ARGUMENT
    );

    check_result(
        graphs_set_axis_limits(
            &test_graph,
            0, 10, -5, 5
        )
        == GRAPHS_OK
    );

    check_result(
        graphs_transform_point(
            &test_graph,
            5, 0,
            &screen_x,
            &screen_y
        )
        == GRAPHS_OK
    );

    check_result(
        graphs_transform_point(
            &test_graph,
            20, 0,
            &screen_x,
            &screen_y
        )
        == GRAPHS_ERROR_OUT_OF_RANGE
    );

    check_result(
        graphs_transform_point(
            &test_graph,
            NAN, 0,
            &screen_x,
            &screen_y
        )
        == GRAPHS_ERROR_INVALID_ARGUMENT
    );

    /* Invalid layout: margins consume the whole width. */
    test_graph.margin_left = 100;
    test_graph.margin_right = 0;

    status = graphs_calculate_layout(&test_graph);

    check_result(status == GRAPHS_ERROR_INVALID_ARGUMENT);
}

/* -------------------------------------------------- */
/* Main                                                */
/* -------------------------------------------------- */

int main(void)
{
    MPU_Config();
    HAL_Init();
    SystemClock_Config();

    if (ra8875_init() != 0)
    {
        while (1)
        {
        }
    }

    graphs_ra8875_init_backend(&backend);

    run_api_tests();

    while (1)
    {
        page_multiple_series();
        HAL_Delay(PAGE_DELAY_MS);

        page_manual_limits();
        HAL_Delay(PAGE_DELAY_MS);

        page_invalid_values();
        HAL_Delay(PAGE_DELAY_MS);

        page_constant_values();
        HAL_Delay(PAGE_DELAY_MS);

        page_max_series();
        HAL_Delay(PAGE_DELAY_MS);
    }
}
