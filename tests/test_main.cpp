#include <catch2/catch_test_macros.hpp>
#include <catch2/matchers/catch_matchers_floating_point.hpp>
#include <verve/core/types.h>
#include <verve/core/math.h>
#include <verve/physics/collision.h>
#include <verve/physics/rigidbody.h>

using namespace verve;
using namespace verve::math;
using Catch::Matchers::WithinAbs;

// ── Core Types ─────────────────────────────────────────────────────────────

TEST_CASE("EntityID is 32-bit unsigned", "[core]") {
    REQUIRE(sizeof(EntityID) == 4);
}

TEST_CASE("INVALID_ENTITY is zero", "[core]") {
    REQUIRE(INVALID_ENTITY == 0);
}

// ── Utilities ──────────────────────────────────────────────────────────────

TEST_CASE("Radians/degrees conversion", "[math]") {
    REQUIRE_THAT(radians(180.0f), WithinAbs(PI, 1e-5));
    REQUIRE_THAT(radians(90.0f), WithinAbs(HALF_PI, 1e-5));
    REQUIRE_THAT(degrees(PI), WithinAbs(180.0f, 1e-3));
}

TEST_CASE("Clamp", "[math]") {
    REQUIRE(clamp(5.0f, 0.0f, 10.0f) == 5.0f);
    REQUIRE(clamp(-1.0f, 0.0f, 10.0f) == 0.0f);
    REQUIRE(clamp(15.0f, 0.0f, 10.0f) == 10.0f);
}

TEST_CASE("Lerp scalar", "[math]") {
    REQUIRE_THAT(lerp(0.0f, 10.0f, 0.5f), WithinAbs(5.0f, 1e-5));
    REQUIRE_THAT(lerp(0.0f, 10.0f, 0.0f), WithinAbs(0.0f, 1e-5));
    REQUIRE_THAT(lerp(0.0f, 10.0f, 1.0f), WithinAbs(10.0f, 1e-5));
}

// ── Vec2 ───────────────────────────────────────────────────────────────────

TEST_CASE("Vec2 default is zero", "[math]") {
    Vec2 v;
    REQUIRE(v.x == 0.0f);
    REQUIRE(v.y == 0.0f);
}

TEST_CASE("Vec2 arithmetic", "[math]") {
    Vec2 a{3.0f, 4.0f};
    Vec2 b{1.0f, 2.0f};

    auto sum = a + b;
    REQUIRE(sum.x == 4.0f);
    REQUIRE(sum.y == 6.0f);

    auto diff = a - b;
    REQUIRE(diff.x == 2.0f);
    REQUIRE(diff.y == 2.0f);

    auto scaled = a * 2.0f;
    REQUIRE(scaled.x == 6.0f);
    REQUIRE(scaled.y == 8.0f);

    auto lscaled = 2.0f * a;
    REQUIRE(lscaled.x == 6.0f);
}

TEST_CASE("Vec2 dot product", "[math]") {
    REQUIRE_THAT(dot(Vec2{1, 0}, Vec2{0, 1}), WithinAbs(0.0f, 1e-5));
    REQUIRE_THAT(dot(Vec2{1, 0}, Vec2{1, 0}), WithinAbs(1.0f, 1e-5));
}

TEST_CASE("Vec2 length and normalize", "[math]") {
    Vec2 v{3.0f, 4.0f};
    REQUIRE_THAT(length(v), WithinAbs(5.0f, 1e-5));

    Vec2 n = normalize(v);
    REQUIRE_THAT(length(n), WithinAbs(1.0f, 1e-5));
    REQUIRE_THAT(n.x, WithinAbs(0.6f, 1e-5));
    REQUIRE_THAT(n.y, WithinAbs(0.8f, 1e-5));
}

// ── Vec3 ───────────────────────────────────────────────────────────────────

TEST_CASE("Vec3 default is zero", "[math]") {
    Vec3 v;
    REQUIRE(v.x == 0.0f);
    REQUIRE(v.y == 0.0f);
    REQUIRE(v.z == 0.0f);
}

TEST_CASE("Vec3 arithmetic", "[math]") {
    Vec3 a{1, 2, 3};
    Vec3 b{4, 5, 6};

    auto sum = a + b;
    REQUIRE(sum.x == 5.0f);
    REQUIRE(sum.y == 7.0f);
    REQUIRE(sum.z == 9.0f);

    auto neg = -a;
    REQUIRE(neg.x == -1.0f);
}

TEST_CASE("Vec3 dot product", "[math]") {
    REQUIRE_THAT(dot(Vec3{1, 0, 0}, Vec3{0, 1, 0}), WithinAbs(0.0f, 1e-5));
    REQUIRE_THAT(dot(Vec3{1, 2, 3}, Vec3{4, 5, 6}), WithinAbs(32.0f, 1e-5));
}

TEST_CASE("Vec3 cross product", "[math]") {
    Vec3 r = cross(Vec3{1, 0, 0}, Vec3{0, 1, 0});
    REQUIRE_THAT(r.x, WithinAbs(0.0f, 1e-5));
    REQUIRE_THAT(r.y, WithinAbs(0.0f, 1e-5));
    REQUIRE_THAT(r.z, WithinAbs(1.0f, 1e-5));
}

TEST_CASE("Vec3 length and normalize", "[math]") {
    Vec3 v{1, 2, 2};
    REQUIRE_THAT(length(v), WithinAbs(3.0f, 1e-5));

    Vec3 n = normalize(v);
    REQUIRE_THAT(length(n), WithinAbs(1.0f, 1e-5));
}

TEST_CASE("Vec3 distance", "[math]") {
    REQUIRE_THAT(distance(Vec3{0,0,0}, Vec3{3,4,0}), WithinAbs(5.0f, 1e-5));
}

TEST_CASE("Vec3 lerp", "[math]") {
    Vec3 a{0, 0, 0};
    Vec3 b{10, 20, 30};
    Vec3 mid = lerp(a, b, 0.5f);
    REQUIRE_THAT(mid.x, WithinAbs(5.0f, 1e-5));
    REQUIRE_THAT(mid.y, WithinAbs(10.0f, 1e-5));
    REQUIRE_THAT(mid.z, WithinAbs(15.0f, 1e-5));
}

TEST_CASE("Vec3 reflect", "[math]") {
    Vec3 inc{1, -1, 0};
    Vec3 norm{0, 1, 0};
    Vec3 r = reflect(inc, norm);
    REQUIRE_THAT(r.x, WithinAbs(1.0f, 1e-5));
    REQUIRE_THAT(r.y, WithinAbs(1.0f, 1e-5));
}

TEST_CASE("Vec3 compound assignment", "[math]") {
    Vec3 v{1, 2, 3};
    v += Vec3{1, 1, 1};
    REQUIRE(v.x == 2.0f);
    v *= 2.0f;
    REQUIRE(v.x == 4.0f);
}

// ── Vec4 ───────────────────────────────────────────────────────────────────

TEST_CASE("Vec4 from Vec3", "[math]") {
    Vec4 v{Vec3{1, 2, 3}, 1.0f};
    REQUIRE(v.x == 1.0f);
    REQUIRE(v.w == 1.0f);
    Vec3 xyz = v.xyz();
    REQUIRE(xyz.z == 3.0f);
}

TEST_CASE("Vec4 dot", "[math]") {
    REQUIRE_THAT(dot(Vec4{1,0,0,0}, Vec4{0,1,0,0}), WithinAbs(0.0f, 1e-5));
}

// ── Mat4 ───────────────────────────────────────────────────────────────────

TEST_CASE("Mat4 identity", "[math]") {
    Mat4 I = Mat4::identity();
    REQUIRE(I[0][0] == 1.0f);
    REQUIRE(I[1][1] == 1.0f);
    REQUIRE(I[2][2] == 1.0f);
    REQUIRE(I[3][3] == 1.0f);
    REQUIRE(I[0][1] == 0.0f);
}

TEST_CASE("Mat4 * identity = same", "[math]") {
    Mat4 I = Mat4::identity();
    Mat4 A = translate(I, Vec3{5, 10, 15});
    Mat4 B = A * I;
    for (int c = 0; c < 4; ++c)
        for (int r = 0; r < 4; ++r)
            REQUIRE_THAT(B[c][r], WithinAbs(A[c][r], 1e-5));
}

TEST_CASE("Mat4 * Vec4 identity", "[math]") {
    Vec4 v{1, 2, 3, 1};
    Vec4 r = Mat4::identity() * v;
    REQUIRE_THAT(r.x, WithinAbs(1.0f, 1e-5));
    REQUIRE_THAT(r.y, WithinAbs(2.0f, 1e-5));
    REQUIRE_THAT(r.z, WithinAbs(3.0f, 1e-5));
}

TEST_CASE("Mat4 translation", "[math]") {
    Mat4 t = translate(Mat4::identity(), Vec3{5, 10, 15});
    Vec4 v = t * Vec4{0, 0, 0, 1};
    REQUIRE_THAT(v.x, WithinAbs(5.0f, 1e-5));
    REQUIRE_THAT(v.y, WithinAbs(10.0f, 1e-5));
    REQUIRE_THAT(v.z, WithinAbs(15.0f, 1e-5));
}

TEST_CASE("Mat4 scale", "[math]") {
    Mat4 s = scale(Mat4::identity(), Vec3{2, 3, 4});
    Vec4 v = s * Vec4{1, 1, 1, 1};
    REQUIRE_THAT(v.x, WithinAbs(2.0f, 1e-5));
    REQUIRE_THAT(v.y, WithinAbs(3.0f, 1e-5));
    REQUIRE_THAT(v.z, WithinAbs(4.0f, 1e-5));
}

TEST_CASE("Mat4 rotation 90 degrees around Z", "[math]") {
    Mat4 r = rotate(Mat4::identity(), radians(90.0f), Vec3{0, 0, 1});
    Vec4 v = r * Vec4{1, 0, 0, 1};
    REQUIRE_THAT(v.x, WithinAbs(0.0f, 1e-4));
    REQUIRE_THAT(v.y, WithinAbs(1.0f, 1e-4));
}

TEST_CASE("Mat4 perspective produces valid projection", "[math]") {
    Mat4 p = perspective(radians(60.0f), 16.0f/9.0f, 0.1f, 100.0f);
    REQUIRE(p[2][3] == -1.0f); // w = -z
    REQUIRE(p[0][0] != 0.0f);
}

TEST_CASE("Mat4 ortho", "[math]") {
    Mat4 o = ortho(-1, 1, -1, 1, -1, 1);
    Vec4 center = o * Vec4{0, 0, 0, 1};
    REQUIRE_THAT(center.x, WithinAbs(0.0f, 1e-5));
    REQUIRE_THAT(center.y, WithinAbs(0.0f, 1e-5));
}

TEST_CASE("Mat4 lookAt", "[math]") {
    Mat4 v = lookAt(Vec3{0, 0, 5}, Vec3{0, 0, 0}, Vec3{0, 1, 0});
    Vec4 origin = v * Vec4{0, 0, 0, 1};
    // Origin should be at z = -5 in view space
    REQUIRE_THAT(origin.z, WithinAbs(-5.0f, 1e-4));
}

TEST_CASE("Mat4 inverse of identity is identity", "[math]") {
    Mat4 I = Mat4::identity();
    Mat4 inv = inverse(I);
    for (int c = 0; c < 4; ++c)
        for (int r = 0; r < 4; ++r)
            REQUIRE_THAT(inv[c][r], WithinAbs(I[c][r], 1e-5));
}

TEST_CASE("Mat4 inverse of translation", "[math]") {
    Mat4 t = translate(Mat4::identity(), Vec3{3, 7, 11});
    Mat4 inv = inverse(t);
    Mat4 product = t * inv;
    // Should be identity
    for (int c = 0; c < 4; ++c)
        for (int r = 0; r < 4; ++r) {
            float expected = (c == r) ? 1.0f : 0.0f;
            REQUIRE_THAT(product[c][r], WithinAbs(expected, 1e-4));
        }
}

TEST_CASE("Mat4 transpose", "[math]") {
    Mat4 m = Mat4::identity();
    m[3][0] = 5.0f; // col 3, row 0
    Mat4 t = transpose(m);
    REQUIRE_THAT(t[0][3], WithinAbs(5.0f, 1e-5));
}

// ── Quaternion ─────────────────────────────────────────────────────────────

TEST_CASE("Quat default is identity", "[math]") {
    Quat q;
    REQUIRE(q.w == 1.0f);
    REQUIRE(q.x == 0.0f);
}

TEST_CASE("Quat from axis-angle", "[math]") {
    Quat q = Quat::fromAxisAngle(Vec3{0, 0, 1}, radians(90.0f));
    REQUIRE_THAT(length(q), WithinAbs(1.0f, 1e-5));
}

TEST_CASE("Quat rotation matches Mat4 rotation", "[math]") {
    Vec3 axis{0, 1, 0};
    float angle = radians(45.0f);

    // Quaternion path
    Quat q = Quat::fromAxisAngle(axis, angle);
    Vec3 vq = rotate(q, Vec3{1, 0, 0});

    // Matrix path
    Mat4 m = math::rotate(Mat4::identity(), angle, axis);
    Vec4 vm4 = m * Vec4{1, 0, 0, 1};

    REQUIRE_THAT(vq.x, WithinAbs(vm4.x, 1e-4));
    REQUIRE_THAT(vq.y, WithinAbs(vm4.y, 1e-4));
    REQUIRE_THAT(vq.z, WithinAbs(vm4.z, 1e-4));
}

TEST_CASE("Quat to Mat4 round-trip", "[math]") {
    Quat q = Quat::fromAxisAngle(Vec3{0, 1, 0}, radians(60.0f));
    Mat4 m = toMat4(q);
    Quat q2 = toQuat(m);

    // Should be same rotation (may differ in sign)
    float d = math::abs(dot(q, q2));
    REQUIRE_THAT(d, WithinAbs(1.0f, 1e-4));
}

TEST_CASE("Quat slerp endpoints", "[math]") {
    Quat a = Quat::fromAxisAngle(Vec3{0,1,0}, radians(0.0f));
    Quat b = Quat::fromAxisAngle(Vec3{0,1,0}, radians(90.0f));

    Quat s0 = slerp(a, b, 0.0f);
    REQUIRE_THAT(dot(s0, a), WithinAbs(1.0f, 1e-4));

    Quat s1 = slerp(a, b, 1.0f);
    REQUIRE_THAT(math::abs(dot(s1, b)), WithinAbs(1.0f, 1e-4));
}

TEST_CASE("Quat slerp midpoint", "[math]") {
    Quat a = Quat::fromAxisAngle(Vec3{0,1,0}, radians(0.0f));
    Quat b = Quat::fromAxisAngle(Vec3{0,1,0}, radians(90.0f));
    Quat mid = slerp(a, b, 0.5f);

    // Should be ~45 degrees around Y
    Quat expected = Quat::fromAxisAngle(Vec3{0,1,0}, radians(45.0f));
    REQUIRE_THAT(math::abs(dot(mid, expected)), WithinAbs(1.0f, 1e-3));
}

TEST_CASE("Quat fromEuler", "[math]") {
    Quat q = Quat::fromEuler(0, radians(90.0f), 0);
    REQUIRE_THAT(length(q), WithinAbs(1.0f, 1e-5));

    Vec3 v = rotate(q, Vec3{1, 0, 0});
    REQUIRE_THAT(v.x, WithinAbs(0.0f, 1e-4));
    REQUIRE_THAT(v.z, WithinAbs(-1.0f, 1e-4));
}

// ── Physics (existing) ─────────────────────────────────────────────────────

TEST_CASE("AABB can be constructed", "[physics]") {
    physics::AABB box{{-1, -1, -1}, {1, 1, 1}};
    REQUIRE(box.min.x == -1.0f);
    REQUIRE(box.max.x == 1.0f);
}

TEST_CASE("RigidBody default mass is 1", "[physics]") {
    physics::RigidBody rb;
    REQUIRE(rb.mass == 1.0f);
}
