#pragma once

// Verve Engine — Math Library
// Follows GLM/GLSL conventions: free functions, radians, column-major matrices

#include <cmath>
#include <cstdint>

namespace verve::math {

// ── Constants ──────────────────────────────────────────────────────────────

constexpr float PI       = 3.14159265358979323846f;
constexpr float TWO_PI   = 2.0f * PI;
constexpr float HALF_PI  = PI / 2.0f;
constexpr float EPSILON  = 1e-6f;

// ── Utility Functions ──────────────────────────────────────────────────────

inline constexpr float radians(float degrees) { return degrees * (PI / 180.0f); }
inline constexpr float degrees(float radians) { return radians * (180.0f / PI); }

inline constexpr float clamp(float v, float lo, float hi) {
    return (v < lo) ? lo : (v > hi) ? hi : v;
}

inline constexpr float lerp(float a, float b, float t) {
    return a + t * (b - a);
}

inline float abs(float v) { return std::fabs(v); }
inline float sqrt(float v) { return std::sqrt(v); }

// ── Vec2 ───────────────────────────────────────────────────────────────────

struct Vec2 {
    float x = 0.0f;
    float y = 0.0f;

    constexpr Vec2() = default;
    constexpr Vec2(float x, float y) : x(x), y(y) {}
    constexpr explicit Vec2(float s) : x(s), y(s) {}

    float& operator[](int i) { return (&x)[i]; }
    const float& operator[](int i) const { return (&x)[i]; }

    constexpr Vec2 operator+(const Vec2& r) const { return {x + r.x, y + r.y}; }
    constexpr Vec2 operator-(const Vec2& r) const { return {x - r.x, y - r.y}; }
    constexpr Vec2 operator*(float s) const { return {x * s, y * s}; }
    constexpr Vec2 operator/(float s) const { return {x / s, y / s}; }
    constexpr Vec2 operator-() const { return {-x, -y}; }

    Vec2& operator+=(const Vec2& r) { x += r.x; y += r.y; return *this; }
    Vec2& operator-=(const Vec2& r) { x -= r.x; y -= r.y; return *this; }
    Vec2& operator*=(float s) { x *= s; y *= s; return *this; }
    Vec2& operator/=(float s) { x /= s; y /= s; return *this; }

    constexpr bool operator==(const Vec2& r) const { return x == r.x && y == r.y; }
    constexpr bool operator!=(const Vec2& r) const { return !(*this == r); }
};

inline constexpr Vec2 operator*(float s, const Vec2& v) { return v * s; }

inline constexpr float dot(const Vec2& a, const Vec2& b) {
    return a.x * b.x + a.y * b.y;
}

inline float length(const Vec2& v) { return sqrt(dot(v, v)); }
inline float distance(const Vec2& a, const Vec2& b) { return length(b - a); }

inline Vec2 normalize(const Vec2& v) {
    float len = length(v);
    return (len > EPSILON) ? v / len : Vec2{};
}

inline constexpr Vec2 lerp(const Vec2& a, const Vec2& b, float t) {
    return {lerp(a.x, b.x, t), lerp(a.y, b.y, t)};
}

// ── Vec3 ───────────────────────────────────────────────────────────────────

struct Vec3 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;

    constexpr Vec3() = default;
    constexpr Vec3(float x, float y, float z) : x(x), y(y), z(z) {}
    constexpr explicit Vec3(float s) : x(s), y(s), z(s) {}

    float& operator[](int i) { return (&x)[i]; }
    const float& operator[](int i) const { return (&x)[i]; }

    constexpr Vec3 operator+(const Vec3& r) const { return {x + r.x, y + r.y, z + r.z}; }
    constexpr Vec3 operator-(const Vec3& r) const { return {x - r.x, y - r.y, z - r.z}; }
    constexpr Vec3 operator*(float s) const { return {x * s, y * s, z * s}; }
    constexpr Vec3 operator/(float s) const { return {x / s, y / s, z / s}; }
    constexpr Vec3 operator-() const { return {-x, -y, -z}; }

    Vec3& operator+=(const Vec3& r) { x += r.x; y += r.y; z += r.z; return *this; }
    Vec3& operator-=(const Vec3& r) { x -= r.x; y -= r.y; z -= r.z; return *this; }
    Vec3& operator*=(float s) { x *= s; y *= s; z *= s; return *this; }
    Vec3& operator/=(float s) { x /= s; y /= s; z /= s; return *this; }

    constexpr bool operator==(const Vec3& r) const { return x == r.x && y == r.y && z == r.z; }
    constexpr bool operator!=(const Vec3& r) const { return !(*this == r); }
};

inline constexpr Vec3 operator*(float s, const Vec3& v) { return v * s; }

inline constexpr float dot(const Vec3& a, const Vec3& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline constexpr Vec3 cross(const Vec3& a, const Vec3& b) {
    return {
        a.y * b.z - a.z * b.y,
        a.z * b.x - a.x * b.z,
        a.x * b.y - a.y * b.x
    };
}

inline float length(const Vec3& v) { return sqrt(dot(v, v)); }
inline float distance(const Vec3& a, const Vec3& b) { return length(b - a); }

inline Vec3 normalize(const Vec3& v) {
    float len = length(v);
    return (len > EPSILON) ? v / len : Vec3{};
}

inline constexpr Vec3 lerp(const Vec3& a, const Vec3& b, float t) {
    return {lerp(a.x, b.x, t), lerp(a.y, b.y, t), lerp(a.z, b.z, t)};
}

inline Vec3 reflect(const Vec3& incident, const Vec3& normal) {
    return incident - 2.0f * dot(incident, normal) * normal;
}

// ── Vec4 ───────────────────────────────────────────────────────────────────

struct Vec4 {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    float w = 0.0f;

    constexpr Vec4() = default;
    constexpr Vec4(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
    constexpr Vec4(const Vec3& v, float w) : x(v.x), y(v.y), z(v.z), w(w) {}
    constexpr explicit Vec4(float s) : x(s), y(s), z(s), w(s) {}

    float& operator[](int i) { return (&x)[i]; }
    const float& operator[](int i) const { return (&x)[i]; }

    constexpr Vec3 xyz() const { return {x, y, z}; }

    constexpr Vec4 operator+(const Vec4& r) const { return {x + r.x, y + r.y, z + r.z, w + r.w}; }
    constexpr Vec4 operator-(const Vec4& r) const { return {x - r.x, y - r.y, z - r.z, w - r.w}; }
    constexpr Vec4 operator*(float s) const { return {x * s, y * s, z * s, w * s}; }
    constexpr Vec4 operator/(float s) const { return {x / s, y / s, z / s, w / s}; }
    constexpr Vec4 operator-() const { return {-x, -y, -z, -w}; }

    Vec4& operator+=(const Vec4& r) { x += r.x; y += r.y; z += r.z; w += r.w; return *this; }
    Vec4& operator-=(const Vec4& r) { x -= r.x; y -= r.y; z -= r.z; w -= r.w; return *this; }
    Vec4& operator*=(float s) { x *= s; y *= s; z *= s; w *= s; return *this; }
    Vec4& operator/=(float s) { x /= s; y /= s; z /= s; w /= s; return *this; }

    constexpr bool operator==(const Vec4& r) const { return x == r.x && y == r.y && z == r.z && w == r.w; }
    constexpr bool operator!=(const Vec4& r) const { return !(*this == r); }
};

inline constexpr Vec4 operator*(float s, const Vec4& v) { return v * s; }

inline constexpr float dot(const Vec4& a, const Vec4& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w;
}

inline float length(const Vec4& v) { return sqrt(dot(v, v)); }

inline Vec4 normalize(const Vec4& v) {
    float len = length(v);
    return (len > EPSILON) ? v / len : Vec4{};
}

// ── Mat4 (Column-Major) ───────────────────────────────────────────────────
//
// Memory layout: m[col][row], matching OpenGL convention.
// Column 0 = right, Column 1 = up, Column 2 = forward, Column 3 = translation.

struct Mat4 {
    float m[4][4] = {};

    constexpr Mat4() = default;

    static constexpr Mat4 identity() {
        Mat4 r;
        r.m[0][0] = 1; r.m[1][1] = 1; r.m[2][2] = 1; r.m[3][3] = 1;
        return r;
    }

    static constexpr Mat4 diagonal(float s) {
        Mat4 r;
        r.m[0][0] = s; r.m[1][1] = s; r.m[2][2] = s; r.m[3][3] = s;
        return r;
    }

    float* operator[](int col) { return m[col]; }
    const float* operator[](int col) const { return m[col]; }

    // Access as flat array (for OpenGL uniform upload)
    const float* data() const { return &m[0][0]; }
    float* data() { return &m[0][0]; }
};

// Mat4 × Mat4
inline Mat4 operator*(const Mat4& a, const Mat4& b) {
    Mat4 r;
    for (int c = 0; c < 4; ++c)
        for (int row = 0; row < 4; ++row) {
            float sum = 0.0f;
            for (int k = 0; k < 4; ++k)
                sum += a.m[k][row] * b.m[c][k];
            r.m[c][row] = sum;
        }
    return r;
}

// Mat4 × Vec4
inline Vec4 operator*(const Mat4& m, const Vec4& v) {
    return {
        m.m[0][0]*v.x + m.m[1][0]*v.y + m.m[2][0]*v.z + m.m[3][0]*v.w,
        m.m[0][1]*v.x + m.m[1][1]*v.y + m.m[2][1]*v.z + m.m[3][1]*v.w,
        m.m[0][2]*v.x + m.m[1][2]*v.y + m.m[2][2]*v.z + m.m[3][2]*v.w,
        m.m[0][3]*v.x + m.m[1][3]*v.y + m.m[2][3]*v.z + m.m[3][3]*v.w
    };
}

// Translation
inline Mat4 translate(const Mat4& mat, const Vec3& v) {
    Mat4 r = mat;
    // Column 3 += v * columns 0-2
    for (int row = 0; row < 4; ++row)
        r.m[3][row] = mat.m[0][row]*v.x + mat.m[1][row]*v.y + mat.m[2][row]*v.z + mat.m[3][row];
    return r;
}

// Scale
inline Mat4 scale(const Mat4& mat, const Vec3& v) {
    Mat4 r = mat;
    for (int row = 0; row < 4; ++row) {
        r.m[0][row] *= v.x;
        r.m[1][row] *= v.y;
        r.m[2][row] *= v.z;
    }
    return r;
}

// Rotation around arbitrary axis (angle in radians)
inline Mat4 rotate(const Mat4& mat, float angle, const Vec3& axis) {
    float c = std::cos(angle);
    float s = std::sin(angle);
    Vec3 a = normalize(axis);
    Vec3 t = a * (1.0f - c);

    Mat4 rot;
    rot.m[0][0] = c + t.x * a.x;
    rot.m[0][1] = t.x * a.y + s * a.z;
    rot.m[0][2] = t.x * a.z - s * a.y;

    rot.m[1][0] = t.y * a.x - s * a.z;
    rot.m[1][1] = c + t.y * a.y;
    rot.m[1][2] = t.y * a.z + s * a.x;

    rot.m[2][0] = t.z * a.x + s * a.y;
    rot.m[2][1] = t.z * a.y - s * a.x;
    rot.m[2][2] = c + t.z * a.z;

    rot.m[3][3] = 1.0f;

    return mat * rot;
}

// Perspective projection (fov in radians)
inline Mat4 perspective(float fov, float aspect, float near, float far) {
    float tanHalf = std::tan(fov / 2.0f);
    Mat4 r;
    r.m[0][0] = 1.0f / (aspect * tanHalf);
    r.m[1][1] = 1.0f / tanHalf;
    r.m[2][2] = -(far + near) / (far - near);
    r.m[2][3] = -1.0f;
    r.m[3][2] = -(2.0f * far * near) / (far - near);
    return r;
}

// Orthographic projection
inline Mat4 ortho(float left, float right, float bottom, float top, float near, float far) {
    Mat4 r;
    r.m[0][0] = 2.0f / (right - left);
    r.m[1][1] = 2.0f / (top - bottom);
    r.m[2][2] = -2.0f / (far - near);
    r.m[3][0] = -(right + left) / (right - left);
    r.m[3][1] = -(top + bottom) / (top - bottom);
    r.m[3][2] = -(far + near) / (far - near);
    r.m[3][3] = 1.0f;
    return r;
}

// LookAt view matrix
inline Mat4 lookAt(const Vec3& eye, const Vec3& center, const Vec3& up) {
    Vec3 f = normalize(center - eye);
    Vec3 s = normalize(cross(f, up));
    Vec3 u = cross(s, f);

    Mat4 r = Mat4::identity();
    r.m[0][0] =  s.x; r.m[1][0] =  s.y; r.m[2][0] =  s.z;
    r.m[0][1] =  u.x; r.m[1][1] =  u.y; r.m[2][1] =  u.z;
    r.m[0][2] = -f.x; r.m[1][2] = -f.y; r.m[2][2] = -f.z;
    r.m[3][0] = -dot(s, eye);
    r.m[3][1] = -dot(u, eye);
    r.m[3][2] =  dot(f, eye);
    return r;
}

// Inverse (general 4x4) — used for unprojection, etc.
inline Mat4 inverse(const Mat4& m) {
    const float* o = m.data();
    float inv[16];

    inv[0]  =  o[5]*o[10]*o[15] - o[5]*o[11]*o[14] - o[9]*o[6]*o[15] + o[9]*o[7]*o[14] + o[13]*o[6]*o[11] - o[13]*o[7]*o[10];
    inv[4]  = -o[4]*o[10]*o[15] + o[4]*o[11]*o[14] + o[8]*o[6]*o[15] - o[8]*o[7]*o[14] - o[12]*o[6]*o[11] + o[12]*o[7]*o[10];
    inv[8]  =  o[4]*o[9]*o[15]  - o[4]*o[11]*o[13] - o[8]*o[5]*o[15] + o[8]*o[7]*o[13] + o[12]*o[5]*o[11] - o[12]*o[7]*o[9];
    inv[12] = -o[4]*o[9]*o[14]  + o[4]*o[10]*o[13] + o[8]*o[5]*o[14] - o[8]*o[6]*o[13] - o[12]*o[5]*o[10] + o[12]*o[6]*o[9];
    inv[1]  = -o[1]*o[10]*o[15] + o[1]*o[11]*o[14] + o[9]*o[2]*o[15] - o[9]*o[3]*o[14] - o[13]*o[2]*o[11] + o[13]*o[3]*o[10];
    inv[5]  =  o[0]*o[10]*o[15] - o[0]*o[11]*o[14] - o[8]*o[2]*o[15] + o[8]*o[3]*o[14] + o[12]*o[2]*o[11] - o[12]*o[3]*o[10];
    inv[9]  = -o[0]*o[9]*o[15]  + o[0]*o[11]*o[13] + o[8]*o[1]*o[15] - o[8]*o[3]*o[13] - o[12]*o[1]*o[11] + o[12]*o[3]*o[9];
    inv[13] =  o[0]*o[9]*o[14]  - o[0]*o[10]*o[13] - o[8]*o[1]*o[14] + o[8]*o[2]*o[13] + o[12]*o[1]*o[10] - o[12]*o[2]*o[9];
    inv[2]  =  o[1]*o[6]*o[15]  - o[1]*o[7]*o[14]  - o[5]*o[2]*o[15] + o[5]*o[3]*o[14] + o[13]*o[2]*o[7]  - o[13]*o[3]*o[6];
    inv[6]  = -o[0]*o[6]*o[15]  + o[0]*o[7]*o[14]  + o[4]*o[2]*o[15] - o[4]*o[3]*o[14] - o[12]*o[2]*o[7]  + o[12]*o[3]*o[6];
    inv[10] =  o[0]*o[5]*o[15]  - o[0]*o[7]*o[13]  - o[4]*o[1]*o[15] + o[4]*o[3]*o[13] + o[12]*o[1]*o[7]  - o[12]*o[3]*o[5];
    inv[14] = -o[0]*o[5]*o[14]  + o[0]*o[6]*o[13]  + o[4]*o[1]*o[14] - o[4]*o[2]*o[13] - o[12]*o[1]*o[6]  + o[12]*o[2]*o[5];
    inv[3]  = -o[1]*o[6]*o[11]  + o[1]*o[7]*o[10]  + o[5]*o[2]*o[11] - o[5]*o[3]*o[10] - o[9]*o[2]*o[7]   + o[9]*o[3]*o[6];
    inv[7]  =  o[0]*o[6]*o[11]  - o[0]*o[7]*o[10]  - o[4]*o[2]*o[11] + o[4]*o[3]*o[10] + o[8]*o[2]*o[7]   - o[8]*o[3]*o[6];
    inv[11] = -o[0]*o[5]*o[11]  + o[0]*o[7]*o[9]   + o[4]*o[1]*o[11] - o[4]*o[3]*o[9]  - o[8]*o[1]*o[7]   + o[8]*o[3]*o[5];
    inv[15] =  o[0]*o[5]*o[10]  - o[0]*o[6]*o[9]   - o[4]*o[1]*o[10] + o[4]*o[2]*o[9]  + o[8]*o[1]*o[6]   - o[8]*o[2]*o[5];

    float det = o[0]*inv[0] + o[1]*inv[4] + o[2]*inv[8] + o[3]*inv[12];
    if (abs(det) < EPSILON) return Mat4::identity();

    float invDet = 1.0f / det;
    Mat4 result;
    for (int i = 0; i < 16; ++i)
        result.data()[i] = inv[i] * invDet;
    return result;
}

// Transpose
inline constexpr Mat4 transpose(const Mat4& m) {
    Mat4 r;
    for (int c = 0; c < 4; ++c)
        for (int row = 0; row < 4; ++row)
            r.m[c][row] = m.m[row][c];
    return r;
}

// ── Quaternion ─────────────────────────────────────────────────────────────

struct Quat {
    float x = 0.0f;
    float y = 0.0f;
    float z = 0.0f;
    float w = 1.0f; // Identity quaternion by default

    constexpr Quat() = default;
    constexpr Quat(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}

    // From axis-angle (angle in radians)
    static Quat fromAxisAngle(const Vec3& axis, float angle) {
        float half = angle * 0.5f;
        float s = std::sin(half);
        Vec3 a = normalize(axis);
        return {a.x * s, a.y * s, a.z * s, std::cos(half)};
    }

    // From Euler angles (pitch=X, yaw=Y, roll=Z in radians)
    // Rotation order: Y * X * Z (yaw, then pitch, then roll)
    static Quat fromEuler(float pitch, float yaw, float roll) {
        float cp = std::cos(pitch * 0.5f), sp = std::sin(pitch * 0.5f);
        float cy = std::cos(yaw   * 0.5f), sy = std::sin(yaw   * 0.5f);
        float cr = std::cos(roll  * 0.5f), sr = std::sin(roll  * 0.5f);
        return {
            cy * sp * cr + sy * cp * sr,
            sy * cp * cr - cy * sp * sr,
            cy * cp * sr - sy * sp * cr,
            cy * cp * cr + sy * sp * sr
        };
    }

    constexpr Quat operator*(const Quat& r) const {
        return {
            w*r.x + x*r.w + y*r.z - z*r.y,
            w*r.y - x*r.z + y*r.w + z*r.x,
            w*r.z + x*r.y - y*r.x + z*r.w,
            w*r.w - x*r.x - y*r.y - z*r.z
        };
    }

    constexpr Quat operator-() const { return {-x, -y, -z, -w}; }
};

inline float length(const Quat& q) {
    return sqrt(q.x*q.x + q.y*q.y + q.z*q.z + q.w*q.w);
}

inline Quat normalize(const Quat& q) {
    float len = length(q);
    if (len < EPSILON) return Quat{};
    float inv = 1.0f / len;
    return {q.x * inv, q.y * inv, q.z * inv, q.w * inv};
}

inline constexpr Quat conjugate(const Quat& q) {
    return {-q.x, -q.y, -q.z, q.w};
}

inline constexpr float dot(const Quat& a, const Quat& b) {
    return a.x*b.x + a.y*b.y + a.z*b.z + a.w*b.w;
}

// Spherical linear interpolation
inline Quat slerp(const Quat& a, const Quat& b, float t) {
    Quat b2 = b;
    float d = dot(a, b);

    // Take shortest path
    if (d < 0.0f) {
        b2 = -b2;
        d = -d;
    }

    // If very close, fall back to linear interpolation
    if (d > 0.9995f) {
        Quat r = {
            a.x + t * (b2.x - a.x),
            a.y + t * (b2.y - a.y),
            a.z + t * (b2.z - a.z),
            a.w + t * (b2.w - a.w)
        };
        return normalize(r);
    }

    float theta = std::acos(d);
    float sinTheta = std::sin(theta);
    float wa = std::sin((1.0f - t) * theta) / sinTheta;
    float wb = std::sin(t * theta) / sinTheta;

    return {
        wa * a.x + wb * b2.x,
        wa * a.y + wb * b2.y,
        wa * a.z + wb * b2.z,
        wa * a.w + wb * b2.w
    };
}

// Quaternion → Rotation Matrix
inline Mat4 toMat4(const Quat& q) {
    float xx = q.x * q.x, yy = q.y * q.y, zz = q.z * q.z;
    float xy = q.x * q.y, xz = q.x * q.z, yz = q.y * q.z;
    float wx = q.w * q.x, wy = q.w * q.y, wz = q.w * q.z;

    Mat4 r = Mat4::identity();
    r.m[0][0] = 1.0f - 2.0f * (yy + zz);
    r.m[0][1] = 2.0f * (xy + wz);
    r.m[0][2] = 2.0f * (xz - wy);

    r.m[1][0] = 2.0f * (xy - wz);
    r.m[1][1] = 1.0f - 2.0f * (xx + zz);
    r.m[1][2] = 2.0f * (yz + wx);

    r.m[2][0] = 2.0f * (xz + wy);
    r.m[2][1] = 2.0f * (yz - wx);
    r.m[2][2] = 1.0f - 2.0f * (xx + yy);
    return r;
}

// Rotation Matrix → Quaternion (column-major: m[col][row])
inline Quat toQuat(const Mat4& m) {
    // m[col][row]: m[0][0]=R00, m[1][1]=R11, m[2][2]=R22
    // m[col][row] with col-major means R(row,col) = m[col][row]
    float trace = m.m[0][0] + m.m[1][1] + m.m[2][2];
    Quat q;
    if (trace > 0.0f) {
        float s = 0.5f / sqrt(trace + 1.0f);
        q.w = 0.25f / s;
        q.x = (m.m[1][2] - m.m[2][1]) * s; // R(2,1) - R(1,2)
        q.y = (m.m[2][0] - m.m[0][2]) * s; // R(0,2) - R(2,0)
        q.z = (m.m[0][1] - m.m[1][0]) * s; // R(1,0) - R(0,1)
    } else if (m.m[0][0] > m.m[1][1] && m.m[0][0] > m.m[2][2]) {
        float s = 2.0f * sqrt(1.0f + m.m[0][0] - m.m[1][1] - m.m[2][2]);
        q.w = (m.m[1][2] - m.m[2][1]) / s;
        q.x = 0.25f * s;
        q.y = (m.m[0][1] + m.m[1][0]) / s;
        q.z = (m.m[0][2] + m.m[2][0]) / s;
    } else if (m.m[1][1] > m.m[2][2]) {
        float s = 2.0f * sqrt(1.0f + m.m[1][1] - m.m[0][0] - m.m[2][2]);
        q.w = (m.m[2][0] - m.m[0][2]) / s;
        q.x = (m.m[0][1] + m.m[1][0]) / s;
        q.y = 0.25f * s;
        q.z = (m.m[1][2] + m.m[2][1]) / s;
    } else {
        float s = 2.0f * sqrt(1.0f + m.m[2][2] - m.m[0][0] - m.m[1][1]);
        q.w = (m.m[0][1] - m.m[1][0]) / s;
        q.x = (m.m[0][2] + m.m[2][0]) / s;
        q.y = (m.m[1][2] + m.m[2][1]) / s;
        q.z = 0.25f * s;
    }
    return normalize(q);
}

// Rotate a Vec3 by a quaternion
inline Vec3 rotate(const Quat& q, const Vec3& v) {
    Vec3 qv{q.x, q.y, q.z};
    Vec3 uv = cross(qv, v);
    Vec3 uuv = cross(qv, uv);
    return v + ((uv * q.w) + uuv) * 2.0f;
}

} // namespace verve::math
