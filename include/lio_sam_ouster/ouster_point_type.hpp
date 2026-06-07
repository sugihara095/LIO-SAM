#pragma once
#include <pcl/point_types.h>
#include <pcl/register_point_struct.h>
#include <Eigen/Core>

struct VelodynePointXYZIRT
{
    PCL_ADD_POINT4D;
    PCL_ADD_INTENSITY
    uint16_t ring;
    float time;
    EIGEN_MAKE_ALIGNED_OPERATOR_NEW
} EIGEN_ALIGN16;

POINT_CLOUD_REGISTER_POINT_STRUCT(
    VelodynePointXYZIRT,
    (float, x, x)
    (float, y, y)
    (float, z, z)
    (float, intensity, intensity)
    (uint16_t, ring, ring)
    (float, time, time)
)

struct OusterPointXYZIRTPose
{
    PCL_ADD_POINT4D;        // x, y, z
    float intensity;
    uint32_t t;
    uint16_t reflectivity;
    uint16_t ring;
    uint16_t ambient;
    uint32_t range;
    float time;             // 元の time
    float lidar_x;
    float lidar_y;
    float lidar_z;
    float qx_refl_corrected;
    float qy_int_corrected;
    float qz_dist_to_lidar;
    float qw_incident_angle;

    // ---- 法線 ----
    PCL_ADD_NORMAL4D;   // 法線 (normal_x, normal_y, normal_z) と curvature を追加し、
                       // getNormalVector4fMap() などの accessor を自動生成
    EIGEN_MAKE_ALIGNED_OPERATOR_NEW
} EIGEN_ALIGN16;

POINT_CLOUD_REGISTER_POINT_STRUCT(
    OusterPointXYZIRTPose,
    (float, x, x)
    (float, y, y)
    (float, z, z)
    (float, intensity, intensity)
    (uint32_t, t, t)
    (uint16_t, reflectivity, reflectivity)
    (uint16_t, ring, ring)
    (uint16_t, ambient, ambient)
    (uint32_t, range, range)
    (float, time, time)
    (float, lidar_x, lidar_x)
    (float, lidar_y, lidar_y)
    (float, lidar_z, lidar_z)
    (float, qx_refl_corrected, qx_refl_corrected)
    (float, qy_int_corrected, qy_int_corrected)
    (float, qz_dist_to_lidar, qz_dist_to_lidar)
    (float, qw_incident_angle, qw_incident_angle)
    (float, normal_x, normal_x)
    (float, normal_y, normal_y)
    (float, normal_z, normal_z)
)

struct OusterPointXYZIRT
{
    PCL_ADD_POINT4D;
    float intensity;
    uint32_t t;
    uint16_t reflectivity;
    uint16_t ring;
    uint16_t ambient;
    uint32_t range;
    float time; // error吐かないように追加した、ousterのtimeはt
    EIGEN_MAKE_ALIGNED_OPERATOR_NEW
} EIGEN_ALIGN16;

POINT_CLOUD_REGISTER_POINT_STRUCT(
    OusterPointXYZIRT,
    (float, x, x)
    (float, y, y)
    (float, z, z)
    (float, intensity, intensity)
    (uint32_t, t, t)
    (uint16_t, reflectivity, reflectivity)
    (uint16_t, ring, ring)
    (uint16_t, ambient, ambient)
    (uint32_t, range, range)
    (float, time, time)
)

