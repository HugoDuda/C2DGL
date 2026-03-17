////////////////////////////////////////////////////////////////////////////////
/// @file Type.h
///
/// @brief C2DGL types
///
/// @author Hugo Duda
///
/// @date 2026-01-11
///
/// @copyright MIT License
////////////////////////////////////////////////////////////////////////////////

#ifndef TYPE_H
    #define TYPE_H
    #define C2DGL_Vector2Eq(vec1, vec2) \
        (vec1.x == vec2.x) && (vec1.y == vec2.y)
    #define C2DGL_ColorEq(color1, color2) \
        (color1.r == color2.r) && \
        (color1.g == color2.g) && \
        (color1.b == color2.b) && \
        (color1.a == color2.a)
    #define C2DGL_RectEq(rect1, rect2)   \
        (rect1.left   == rect2.left)  && \
        (rect1.top    == rect2.top)   && \
        (rect1.width  == rect2.width) && \
        (rect1.height == rect2.height)

///////////////////////////////////////////////////////////////////////////////
/// @brief Structure for manipulating 2-dimensional vectors.
///////////////////////////////////////////////////////////////////////////////
typedef struct Vector2
{
    float x; //< Vertical position
    float y; //< Horizontal position
} Vector2;

typedef struct Color
{
    uint8_t r;
    uint8_t g;
    uint8_t b;
    uint8_t a;
} Color;

typedef struct Rect
{
    float left;
    float top;
    float width;
    float height;
} Rect;

#endif /* TYPE_H */
