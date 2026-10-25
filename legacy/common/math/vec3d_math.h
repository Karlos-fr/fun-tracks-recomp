#ifndef FUNTRACKS_VEC3D_MATH_H
#define FUNTRACKS_VEC3D_MATH_H

#include "base_types.h"

double ft_render_dot_vec3d_with_normalized_difference(
    const FtVec3d *reference,
    const FtVec3d *minuend,
    const FtVec3d *subtrahend);
double ft_render_dot_vec3d(
    const FtVec3d *left,
    const FtVec3d *right);
void ft_render_compute_normalized_difference_cross_product(
    const FtVec3d *first,
    const FtVec3d *origin,
    const FtVec3d *second,
    FtVec3d *result);
void ft_render_cross_vec3d(
    const FtVec3d *left,
    const FtVec3d *right,
    FtVec3d *result);
double ft_render_distance_vec3d(
    const FtVec3d *left,
    const FtVec3d *right);
double ft_render_squared_distance_vec3d(
    const FtVec3d *left,
    const FtVec3d *right);
double ft_render_length_vec3d(const FtVec3d *vector);
void ft_render_normalize_vec3d_in_place(FtVec3d *vector);
void ft_render_divide_vec3d_by_float(FtVec3d *vector, float divisor);
void ft_render_scale_vec3d_by_float(FtVec3d *vector, float scale);
void ft_render_subtract_vec3d_in_place(
    FtVec3d *destination,
    const FtVec3d *subtrahend);
void ft_render_add_vec3d_in_place(
    FtVec3d *destination,
    const FtVec3d *addend);

#endif /* FUNTRACKS_VEC3D_MATH_H */
