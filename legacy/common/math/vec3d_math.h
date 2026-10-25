#ifndef FUNTRACKS_VEC3D_MATH_H
#define FUNTRACKS_VEC3D_MATH_H

#include "base_types.h"

double DotVec3dWithNormalizedDifference(
    const FtVec3d *reference,
    const FtVec3d *minuend,
    const FtVec3d *subtrahend);
double DotVec3d(
    const FtVec3d *left,
    const FtVec3d *right);
void ComputeNormalizedDifferenceCrossProduct(
    const FtVec3d *first,
    const FtVec3d *origin,
    const FtVec3d *second,
    FtVec3d *result);
void CrossVec3d(
    const FtVec3d *left,
    const FtVec3d *right,
    FtVec3d *result);
double DistanceVec3d(
    const FtVec3d *left,
    const FtVec3d *right);
double SquaredDistanceVec3d(
    const FtVec3d *left,
    const FtVec3d *right);
double LengthVec3d(const FtVec3d *vector);
void NormalizeVec3dInPlace(FtVec3d *vector);
void DivideVec3dByFloat(FtVec3d *vector, float divisor);
void ScaleVec3dByFloat(FtVec3d *vector, float scale);
void SubtractVec3dInPlace(
    FtVec3d *destination,
    const FtVec3d *subtrahend);
void AddVec3dInPlace(
    FtVec3d *destination,
    const FtVec3d *addend);

#endif /* FUNTRACKS_VEC3D_MATH_H */
