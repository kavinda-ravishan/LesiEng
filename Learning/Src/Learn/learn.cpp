#include <DirectXMath.h>
#include <cmath>
#include <format>
#include <iostream>

std::ostream& XM_CALLCONV operator<<(std::ostream& os, DirectX::FXMVECTOR v) {
  DirectX::XMFLOAT3 dest;
  DirectX::XMStoreFloat3(&dest, v);
  os << "(" << dest.x << ", " << dest.y << ", " << dest.z << ", " << dest.z << ")";
  return os;
}

std::ostream& XM_CALLCONV operator<<(std::ostream& os, DirectX::FXMMATRIX m) {
    for (int i = 0; i < 4; ++i) {
        os << DirectX::XMVectorGetX(m.r[i]) << "\t";
        os << DirectX::XMVectorGetY(m.r[i]) << "\t";
        os << DirectX::XMVectorGetZ(m.r[i]) << "\t";
        os << DirectX::XMVectorGetW(m.r[i]);
        os << "\n";
    }
    return os;
}

namespace vector_algebra {
// NOTE:
// You can have non-XMVECTOR parameters between XMVECTOR parameters. The 
// same rules apply and the XMVECTOR parameters are counted as if the non-XMVECTOR 
// parameters were not there.

// NOTE:
// The rules for passing XMVECTOR parameters apply to “input" parameters. “Output" 
// XMVECTOR parameters (XMVECTOR& or XMVECTOR*) will not use the SSE/SSE2 registers 
// and so will be treated like non-XMVECTOR parameters.
static inline void XM_CALLCONV RulesForPassingXMVectorParameters(
  DirectX::FXMVECTOR arg_1, // first 3 FXMVECTOR
  DirectX::FXMVECTOR arg_2, // first 3 FXMVECTOR
  DirectX::FXMVECTOR arg_3, // first 3 FXMVECTOR
  DirectX::GXMVECTOR arg_4, // 4th GXMVECTOR
  DirectX::HXMVECTOR arg_5, // 5th and 6th HXMVECTOR
  DirectX::HXMVECTOR arg_6, // 5th and 6th HXMVECTOR
  DirectX::CXMVECTOR arg_7  // Any additional CXMVECTOR
) {}

class RulesForPassingXMVectorParametersToConstructor {
public:
    // do not use the annotation XM_CALLCONV for constructors 
    RulesForPassingXMVectorParametersToConstructor(
        DirectX::FXMVECTOR arg_1, // first 3 FXMVECTOR
        DirectX::FXMVECTOR arg_2, // first 3 FXMVECTOR
        DirectX::FXMVECTOR arg_3, // first 3 FXMVECTOR
        DirectX::CXMVECTOR arg_4  // Any additional CXMVECTOR
    ) {}
};

static inline void XMVecLoadStore() {
    // Init XMFLOAT4
    DirectX::XMFLOAT4 vec4_1{1.1f, 2.2f, 3.3f, 4.4f};
    // load to XMVECTOR from XMFLOAT4
    DirectX::XMVECTOR xm_vec = DirectX::XMLoadFloat4(&vec4_1);
    
    // Get and Set XMVECTOR params
    const float w = DirectX::XMVectorGetW(xm_vec);
    xm_vec = DirectX::XMVectorSetW(xm_vec, w + 0.04f);

    DirectX::XMFLOAT4 vec4_2{};
    // Store in XMFLOAT4 from XMVECTOR
    DirectX::XMStoreFloat4(&vec4_2, xm_vec);

    std::cout << std::format("x: {}, y: {}, z: {}, w: {}\n", vec4_2.x, vec4_2.y, vec4_2.z, vec4_2.w);
}

static inline void XMVecConst() {
    // Constant XMVECTOR instances should use the XMVECTORF32 type.
    const DirectX::XMVECTORF32 c_vec4_1{1, 0, 0, 1};
    const DirectX::XMVECTORF32 c_vec4_2{0, 1, 0, 1};

    // XMVECTORF32 implicitly converts to XMVECTOR for SIMD operations.
    DirectX::XMVECTOR xm_vec_res = DirectX::XMVectorAdd(c_vec4_1, c_vec4_2);

    DirectX::XMFLOAT4 vec4_3{};
    DirectX::XMStoreFloat4(&vec4_3, xm_vec_res);
    std::cout << std::format("x: {}, y: {}, z: {}, w: {}\n", vec4_3.x, vec4_3.y, vec4_3.z, vec4_3.w);
}

static inline void XMVecInt() {
    // You can also create a constant XMVECTOR of integer data using XMVECTORU32:
    const DirectX::XMVECTORU32 c_xm_vec_int {
        0x00000000,0xFFFFFFFF,0x00000000,0x00000000
    };
}

static inline void XMMath() {
    // The DirectX Math library defined the following constants useful for approximating 
    // different expressions involving :
    std::cout << std::format(
        "XM_PI: {}, XM_2PI: {}, XM_1DIVPI: {}, XM_1DIV2PI: {}\n",
        DirectX::XM_PI,
        DirectX::XM_2PI,
        DirectX::XM_1DIVPI,
        DirectX::XM_1DIV2PI
    );

    // In addition, it defines the following inline functions for converting between 
    // radians and degrees:
    const float radians = DirectX::XMConvertToRadians(180);
    const float degrees = DirectX::XMConvertToDegrees(DirectX::XM_PI);

    // It also defi nes min/max functions:
    std::cout << std::format("Min: {}, Max: {}\n", DirectX::XMMin(1, 2), DirectX::XMMax(1, 2));
}

static inline void XMVecSetterFunctions() {
    // Returns the zero vector 0
    DirectX::XMVECTOR xm_vec_zeros = DirectX::XMVectorZero();
    std::cout << "zeros: " << xm_vec_zeros << "\n";

    // Returns the vector (1, 1, 1, 1)
    DirectX::XMVECTOR xm_vec_ones = DirectX::XMVectorSplatOne();
    std::cout << "once: " << xm_vec_ones << "\n";
    
    // Returns the vector (x, y, z, w)
    const float x{1.1f}, y{2.2f}, z{3.3f}, w{4.4f};
    DirectX::XMVECTOR xm_vec_1 = DirectX::XMVectorSet(x, y, z, w);
    std::cout << "set: " << xm_vec_1 << "\n";

    // Returns the vector (s, s, s, s)
    DirectX::XMVECTOR xm_vec_2 = DirectX::XMVectorReplicate(123.456);
    std::cout << "replicate: " << xm_vec_2 << "\n";

    // Returns the vector (vx, vx, vx, vx)
    DirectX::XMVECTOR xm_vec_3 = DirectX::XMVectorSplatX(xm_vec_1);
    std::cout << "splat x: " << xm_vec_3 << "\n";
}

static inline void XMVecFunctions() {
    using namespace DirectX;

    DirectX::XMVECTOR n = DirectX::XMVectorSet(1.0f, 0.0f, 0.0f, 0.0f);
    DirectX::XMVECTOR u = DirectX::XMVectorSet(1.0f, 2.0f, 3.0f, 0.0f);
    DirectX::XMVECTOR v = DirectX::XMVectorSet(-2.0f, 1.0f, -3.0f, 0.0f);
    DirectX::XMVECTOR w = DirectX::XMVectorSet(0.707f, 0.707f, 0.0f, 0.0f);

    // Vector addition: XMVECTOR operator +
    DirectX::XMVECTOR a = u + v;
    // Vector subtraction: XMVECTOR operator - 
    DirectX::XMVECTOR b = u - v;
    // Scalar multiplication: XMVECTOR operator * 
    DirectX::XMVECTOR c = 10.0f*u;
    // ||u||
    DirectX::XMVECTOR L = DirectX::XMVector3Length(u);
    // d = u / ||u||
    DirectX::XMVECTOR d = DirectX::XMVector3Normalize(u);
    // s = u dot v
    DirectX::XMVECTOR s = DirectX::XMVector3Dot(u, v);
    // e = u x v
    DirectX::XMVECTOR e = DirectX::XMVector3Cross(u, v);

     // Find proj_n(w) and perp_n(w)
    DirectX::XMVECTOR proj_w;
    DirectX::XMVECTOR perp_w;
    DirectX::XMVector3ComponentsFromNormal(&proj_w, &perp_w, w, n);

    // Does projW + perpW == w?
    DirectX::XMVECTOR reconstructed = proj_w + perp_w;
    bool equal = DirectX::XMVector3Equal(reconstructed, w) != 0;
    bool not_equal = DirectX::XMVector3NotEqual(reconstructed, w) != 0;
    // The angle between projW and perpW should be 90 degrees.
    XMVECTOR angle_vec = DirectX::XMVector3AngleBetweenVectors(proj_w, perp_w);
    float angle_radians = DirectX::XMVectorGetX(angle_vec);
    float angle_degrees = DirectX::XMConvertToDegrees(angle_radians);

    std::cout << "========== Input Vectors ==========\n";
    std::cout << "n = " << n << '\n';
    std::cout << "u = " << u << '\n';
    std::cout << "v = " << v << '\n';
    std::cout << "w = " << w << "\n\n";

    std::cout << "========== Vector Operations ==========\n";
    std::cout << "u + v = " << a << '\n';
    std::cout << "u - v = " << b << '\n';
    std::cout << "10 * u = " << c << '\n';
    std::cout << "||u|| = " << L << '\n';
    std::cout << "normalize(u) = " << d << '\n';
    std::cout << "u dot v = " << s << '\n';
    std::cout << "u x v = " << e << "\n\n";

    std::cout << "========== Projection ==========\n";
    std::cout << "proj_n(w) = " << proj_w << '\n';
    std::cout << "perp_n(w) = " << perp_w << '\n';
    std::cout << "proj_n(w) + perp_n(w) = "
              << reconstructed << '\n';
    std::cout << "proj_n(w) + perp_n(w) == w : "
              << equal << '\n';
    std::cout << "proj_n(w) + perp_n(w) != w : "
              << not_equal << "\n\n";

    std::cout << "========== Angle ==========\n";
    std::cout << "angle(proj_n(w), perp_n(w)) in radians = "
              << angle_radians << '\n';
    std::cout << "angle(proj_n(w), perp_n(w)) in degrees = "
              << angle_degrees << '\n';
}

static inline void XMVecFunctionsFastLessAcc() {
    // DirectX Math library also includes some estimation methods, which are 
    // less accurate but faster to compute. If you are willing to sacrifi ce some accuracy 
    // for speed, then use the estimate methods. Here are two examples of estimate 

    DirectX::XMVECTOR v = DirectX::XMVectorSet(0.707f, 0.707f, 0.0f, 0.0f);

    std::cout << "Len     : " << DirectX::XMVector3Length(v) << "\n";
    // Returns estimated ||v||
    std::cout << "Len fast: " << DirectX::XMVector3LengthEst(v) << "\n";

    std::cout << "Normalize     : " << DirectX::XMVector3Normalize(v) << "\n";
    // Returns estimated v/||v||
    std::cout << "Normalize fast: " << DirectX::XMVector3NormalizeEst(v) << "\n";
}

static inline void XMVecFloatingPointError() {
    std::cout.precision(8);

    DirectX::XMVECTOR u = DirectX::XMVectorSet(1.0f, 1.0f, 1.0f, 0.0f);
    DirectX::XMVECTOR n = DirectX::XMVector3Normalize(u);
    const float lu = DirectX::XMVectorGetX(DirectX::XMVector3Length(n));
    // Mathematically, the length should be 1. Is it numerically?

    std::cout << "Length: " << lu << "\n";
    if (lu == 1.0f)
        std::cout << "Length 1\n";
    else
        std::cout << "Length not 1\n";

    // Raising 1 to any power should still be 1. Is it?
    float pow_lu = std::powf(lu, 1.0e6f);
    std::cout << "LU^(10^6) = " << pow_lu << "\n";

    const DirectX::XMVECTOR one = DirectX::XMVectorSplatOne();
    const float epsilon = 0.001f;
    const bool equal = DirectX::XMVector3NearEqual(DirectX::XMVectorReplicate(lu), one, DirectX::XMVectorReplicate(epsilon)) != 0;
    if (equal)
        std::cout << "Length 1\n";
    else
        std::cout << "Length not 1\n";
}

static inline void XMVecExercises() {
    DirectX::XMVECTOR p = DirectX::XMVectorSet(2.0f, 2.0f, 1.0f, 0.0f);
    DirectX::XMVECTOR q = DirectX::XMVectorSet(2.0f, -0.5f, 0.5f, 0.1f);
    DirectX::XMVECTOR u = DirectX::XMVectorSet(1.0f, 2.0f, 4.0f, 8.0f);
    DirectX::XMVECTOR v = DirectX::XMVectorSet(-2.0f, 1.0f, -3.0f, 2.5f);
    DirectX::XMVECTOR w = DirectX::XMVectorSet(0.0f, DirectX::XM_PIDIV4, DirectX::XM_PIDIV2, DirectX::XM_PI);
    std::cout << "XMVectorAbs(v)    = " << DirectX::XMVectorAbs(v) << "\n";
    std::cout << "XMVectorCos(w)    = " << DirectX::XMVectorCos(w) << "\n";
    std::cout << "XMVectorLog(u)    = " << DirectX::XMVectorLog(u) << "\n";
    std::cout << "XMVectorExp(p)    = " << DirectX::XMVectorExp(p) << "\n";
    std::cout << "XMVectorPow(u, p) = " << DirectX::XMVectorPow(u, p) << "\n";
    std::cout << "XMVectorSqrt(u)   = " << DirectX::XMVectorSqrt(u) << "\n";

    std::cout << "XMVectorSwizzle(u, 2, 2, 1, 3) = "
        << DirectX::XMVectorSwizzle(u, 2, 2, 1, 3) << "\n";
    std::cout << "XMVectorSwizzle(u, 2, 1, 0, 3) = "
        << DirectX::XMVectorSwizzle(u, 2, 1, 0, 3) << "\n";
    std::cout << "XMVectorMultiply(u, v) = " << DirectX::XMVectorMultiply(u, v) << "\n";
    std::cout << "XMVectorSaturate(q)    = " << DirectX::XMVectorSaturate(q) << "\n";
    std::cout << "XMVectorMin(p, v       = " << DirectX::XMVectorMin(p, v) << "\n";
    std::cout << "XMVectorMax(p, v)      = " << DirectX::XMVectorMax(p, v) << "\n";
}
} // namespace vector_algebra

namespace matrix_algebra {

static inline void XM_CALLCONV RulesForPassingXMMatrixParameters(
DirectX::FXMMATRIX arg_1, // first FXMMATRIX
DirectX::CXMMATRIX arg_2  // Any additional CXMMATRIX
) {}

class RulesForPassingXMMatrixParametersToConstructor {
public:
    // do not use the annotation XM_CALLCONV for constructors 
    RulesForPassingXMMatrixParametersToConstructor(
        DirectX::CXMMATRIX arg_1 // Use CXMMATRIX for all matrix arguments
    ) {}
};

static inline void XMMatLoadStore() {
    DirectX::XMMATRIX xm_mat = DirectX::XMMatrixSet(
        1.1f, 1.2f, 1.3f, 1.4f, 
        2.1f, 2.2f, 2.3f, 2.4f, 
        3.1f, 3.2f, 3.3f, 3.4f, 
        4.1f, 4.2f, 4.3f, 4.4f
    );

    // Just as we use XMFLOAT2 (2D), XMFLOAT3 (3D), and XMFLOAT4 (4D) when storing 
    // vectors in a class, it is recommended, by the DirectXMath documentation to use 
    // the XMFLOAT4X4 type to store matrices as class data members.
    DirectX::XMFLOAT4X4 xm_mat_4x4{};
    DirectX::XMStoreFloat4x4(&xm_mat_4x4, xm_mat);

    DirectX::XMMATRIX xm_mat_2 = DirectX::XMLoadFloat4x4(&xm_mat_4x4);

    std::cout << xm_mat_2;
}

static inline void XMMatFunctions() {

    DirectX::XMMATRIX xm_mat_i = DirectX::XMMatrixIdentity();
    std::cout << "Identity:\n" << xm_mat_i;

    std::cout << "Is Identity: " << DirectX::XMMatrixIsIdentity(xm_mat_i) << "\n";

    DirectX::XMMATRIX xm_mat = DirectX::XMMatrixSet(
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 2.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 4.0f, 0.0f,
        1.0f, 2.0f, 3.0f, 1.0f
    );

    std::cout << "Transpose of xm_mat:\n" << DirectX::XMMatrixTranspose(xm_mat);

    DirectX::XMVECTOR dets = DirectX::XMMatrixDeterminant(xm_mat);
    std::cout << "Dets: " << dets << "\n";

    DirectX::XMMATRIX xm_mat_inv = DirectX::XMMatrixInverse(&dets, xm_mat);
    std::cout << "Inverse:\n" << xm_mat_inv;

    DirectX::XMMATRIX xm_mat_mul_xm_mat_inv = DirectX::XMMatrixMultiply(xm_mat, xm_mat_inv);
    std::cout << "xm_mat x xm_mat_inv:\n" << xm_mat_mul_xm_mat_inv;
}

static inline void XMMatExercises() {
    DirectX::XMMATRIX A(
        1.0f, 0.0f, 0.0f, 0.0f,
        0.0f, 2.0f, 0.0f, 0.0f,
        0.0f, 0.0f, 4.0f, 0.0f,
        1.0f, 2.0f, 3.0f, 1.0f
    );

    DirectX::XMMATRIX B = DirectX::XMMatrixIdentity();

    DirectX::XMMATRIX C = A * B;
    DirectX::XMMATRIX D = DirectX::XMMatrixTranspose(A);
    DirectX::XMVECTOR det = DirectX::XMMatrixDeterminant(A);
    DirectX::XMMATRIX E = DirectX::XMMatrixInverse(&det, A);
    DirectX::XMMATRIX F = A * E;

    std::cout << "A = " << "\n" << A << "\n";
    std::cout << "B = " << "\n" << B << "\n";
    std::cout << "C = A*B = " << "\n" << C << "\n";
    std::cout << "D = transpose(A) = " << "\n" << D << "\n";
    std::cout << "det = determinant(A) = " << det << "\n" << "\n";
    std::cout << "E = inverse(A) = " << "\n" << E << "\n";
    std::cout << "F = A*E = " << "\n" << F << "\n";
}
} // namespace matrix_algebra

namespace transformations {

    static inline void XMTransformationFunctions() {
        // // Constructs a scaling matrix
        DirectX::XMMATRIX xm_mat_scale = DirectX::XMMatrixScaling(1.0f, 2.0f, 3.0f);
        std::cout << "Scale mat [1.0f, 2.0f, 3.0f]:\n" << xm_mat_scale;

        // Constructs a scaling matrix from components in vector
        DirectX::XMMATRIX xm_mat_scale_2 = DirectX::XMMatrixScalingFromVector(DirectX::XMVECTOR{1.0f, 2.0f, 3.0f});
        std::cout << "Scale mat XMVECTOR[1.0f, 2.0f, 3.0f]:\n" << xm_mat_scale_2;

        // Constructs a x-axis rotation matrix
        DirectX::XMMATRIX xm_mat_rot_x_axis_pi = DirectX::XMMatrixRotationX(
            DirectX::XM_PI // Clockwise angle 'Theta' to rotate
        );
        std::cout << "X-axis rotate PI mat:\n" << xm_mat_rot_x_axis_pi;

        // Constructs an arbitrary axis rotation matrix
        DirectX::XMMATRIX xm_mat_rot_arbitrary_axis_pi = DirectX::XMMatrixRotationAxis(DirectX::XMVECTOR{1.0f, 0.0f, 0.0f}, DirectX::XM_PI);
        std::cout << "arbitrary axis rotate PI mat:\n" << xm_mat_rot_arbitrary_axis_pi;

        // Constructs a translation matrix
        DirectX::XMMATRIX xm_mat_translation =DirectX::XMMatrixTranslation(1.0f, 2.0f, 3.0f);
        std::cout << "Translation mat [1.0f, 2.0f, 3.0f]:\n" << xm_mat_translation;

        // Constructs a translation matrix from components in a vector
        DirectX::XMMATRIX xm_mat_translation_2 =DirectX::XMMatrixTranslationFromVector(DirectX::XMVECTOR{1.0f, 2.0f, 3.0f});
        std::cout << "Translation mat XMVECTOR[1.0f, 2.0f, 3.0f]:\n" << xm_mat_translation_2;

        // Combine Scale -> Rotate -> Translate into a single world transform matrix
        DirectX::XMMATRIX xm_mat_world = xm_mat_scale * xm_mat_rot_x_axis_pi * xm_mat_translation;

        // Transforms a 3D point (assumes w = 1, applies translation, and projects back to w = 1)
        DirectX::XMVECTOR point = DirectX::XMVectorSet(1.0f, 1.0f, 1.0f, 0.0f); // Input w is ignored
        DirectX::XMVECTOR transformed_point = DirectX::XMVector3TransformCoord(point, xm_mat_world);
        std::cout << "Transformed point (Coord) [1, 1, 1]: " << transformed_point << "\n";

        // Transforms a 3D direction/normal (assumes w = 0, ignores translation, returns w = 0)
        DirectX::XMVECTOR normal = DirectX::XMVectorSet(0.0f, 1.0f, 0.0f, 1.0f); // Input w is ignored
        DirectX::XMVECTOR transformed_normal = DirectX::XMVector3TransformNormal(normal, xm_mat_world);
        std::cout << "Transformed normal (Normal) [0, 1, 0]: " << transformed_normal << "\n";
    }

} // namespace transformations

void Learn() {

    std::cout.setf(std::ios_base::boolalpha);
    // Check support for SSE2 (Pentium4, AMD K8, and above).
    if (!DirectX::XMVerifyCPUSupport())
    {
        std::cout << "directx math not supported\n";
        return;
    }

    // vector_algebra::XMVecLoadStore();
    // vector_algebra::XMVecConst();
    // vector_algebra::XMVecInt();
    // vector_algebra::XMMath();
    // vector_algebra::XMVecSetterFunctions();
    // vector_algebra::XMVecFunctions();
    // vector_algebra::XMVecFunctionsFastLessAcc();
    // vector_algebra::XMVecFloatingPointError();
    // vector_algebra::XMVecExercises();

    // matrix_algebra::XMMatLoadStore();
    // matrix_algebra::XMMatFunctions();
    // matrix_algebra::XMMatExercises();

    transformations::XMTransformationFunctions();
}
