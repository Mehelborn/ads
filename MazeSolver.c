#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define X_SIZE 6
#define Y_SIZE 12
#define DIRS {{-1, 0}, {0, 1}, {1, 0}, {0, -1}}

typedef struct {
    int row, symbol;
} Point;

typedef struct MazePathArrayList {
    int length;
    int _capacity;

    Point *(*get)(struct MazePathArrayList *, int);
    void (*push)(struct MazePathArrayList *, Point);
    Point (*pop)(struct MazePathArrayList *);
    Point *values;
} MazePathArrayList;

Point *getMazePathArrayList(MazePathArrayList *, int);
void pushMazePathArrayList(MazePathArrayList *, Point);
Point popMazePathArrayList(MazePathArrayList *);
void increaseMazePathArrayListCapacity(MazePathArrayList *);

MazePathArrayList *createMazePathArrayList() {
    MazePathArrayList *array_list = malloc(sizeof(MazePathArrayList));

    array_list->length = 0;
    array_list->_capacity = 10;
    array_list->get = getMazePathArrayList;
    array_list->push = pushMazePathArrayList;
    array_list->pop = popMazePathArrayList;
    array_list->values = malloc(sizeof(Point) * 10);

    return array_list;
}

void increaseMazePathArrayListCapacity(MazePathArrayList *array_list) {
    int old_length = array_list->length;
    int old_capacity = array_list->_capacity;

    int new_capacity = old_capacity * 2;
    Point *new_values = malloc(new_capacity * sizeof(Point));

    memcpy(new_values, array_list->values, old_length * sizeof(Point));

    array_list->values = new_values;
    array_list->_capacity = new_capacity;
}

Point *getMazePathArrayList(MazePathArrayList *array_list, int idx) {
    return &array_list->values[idx];
}

void pushMazePathArrayList(MazePathArrayList *array_list, Point value) {
    if (array_list->length == array_list->_capacity) {
        increaseMazePathArrayListCapacity(array_list);
    }

    array_list->values[array_list->length] = value;
    array_list->length++;
}

Point popMazePathArrayList(MazePathArrayList *array_list) {
    if (array_list->length == 0) {
        return (Point){0, 0};
    }

    array_list->length--;
    return array_list->values[array_list->length - 1];
}

bool walk(char maze[][Y_SIZE], MazePathArrayList *path, char seen[][Y_SIZE],
          Point curr, Point end) {
    if (curr.row == end.row && curr.symbol == end.symbol) {
        path->push(path, end);
        return true;
    }

    if (curr.row > (X_SIZE - 1) || curr.symbol > (Y_SIZE - 1) || curr.row < 0 ||
        curr.symbol < 0) {
        return false;
    }

    if (maze[curr.row][curr.symbol] == '#') {
        return false;
    }

    if (seen[curr.row][curr.symbol] == true) {
        return false;
    }

    seen[curr.row][curr.symbol] = true;
    path->push(path, (Point){curr.row, curr.symbol});

    int dirs[4][2] = DIRS;
    for (int i = 0; i < 4; i++) {
        int x = dirs[i][0];
        int y = dirs[i][1];
        if (walk(maze, path, seen, (Point){curr.row + x, curr.symbol + y},
                 end)) {
            return true;
        }
    }

    path->pop(path);
    return false;
}

int main() {
    char maze[X_SIZE][Y_SIZE] = {
        "##########S#",
        "#        # #",
        "#        # #",
        "# ######## #",
        "#          #",
        "#E##########",
    };
    MazePathArrayList *path = createMazePathArrayList();
    char seen[X_SIZE][Y_SIZE] = {{false}};

    walk(maze, path, seen, (Point){0, 10}, (Point){5, 1});

    int i = 0;
    while (i < path->length) {
        Point point = path->values[i];
        printf("\n%d:%d\n", point.row, point.symbol);
        i++;
    }

    return 0;
}
