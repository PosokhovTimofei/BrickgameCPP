// snake_console/model/coordinate.h
#ifndef COORDINATE_H
#define COORDINATE_H

namespace s21 {
    struct Coordinate {
        int x;
        int y;

        Coordinate(int x = 0, int y = 0) : x(x), y(y) {}
    };
}

#endif // COORDINATE_H
