#include "graphs.h"
#include "graphs_ra8875.h"
#include "ra8875.h"

#define DATA_COUNT 5

static const float x_data[DATA_COUNT] = {
    0, 1, 2, 3, 4
};

static const float y_data[DATA_COUNT] = {
    10, 25, 15, 40, 30
};

static graphs_t graph;
static graphs_backend_t backend;

void graph_example(void)
{
    ra8875_init();
    ra8875_display_on(1);

    graphs_init(&graph, 50, 30, 700, 400);

    graphs_ra8875_init_backend(&backend);
    graphs_set_backend(&graph, &backend);

    graphs_add_series(
        &graph,
        x_data,
        y_data,
        DATA_COUNT,
        GRAPHS_RED
    );

    graphs_draw(&graph);
}