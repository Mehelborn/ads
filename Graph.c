#include <stdlib.h>
typedef struct AdjecancyMatrix {

} AdjecancyMatrix;

typedef struct GraphNode {
    int value;
    int weight;
    struct GraphNode *children;
} GraphNode;

GraphNode *create_graph() {
    GraphNode *node = malloc(sizeof(GraphNode));
    node->value = 0;
    node->children = malloc(sizeof(GraphNode) * 10);
    return node;
}

int main() {
    GraphNode *graph_source = create_graph();

    return 0;
}
