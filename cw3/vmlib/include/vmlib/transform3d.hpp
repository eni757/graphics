#ifndef TRANSFORM3D_HPP_5737C400_DBBB_49FA_B38A_80BC455B1D68
#define TRANSFORM3D_HPP_5737C400_DBBB_49FA_B38A_80BC455B1D68

// SOLUTION_TAGS: gl-(ex-[3456]|cw-3)

#include "stdtypes.hpp"

// Note: for simplicity, we define these only for 4x4 float matrices.

inline
Mat44f make_rotation_x( float aAngle ) noexcept
{
	Mat44f ret{};

	ret[0, 0] = 1.f;
	ret[0, 1] = 0.f;
	ret[0, 2] = 0.f;
	ret[1, 0] = 0.f;
	ret[1, 1] = cos(aAngle);
	ret[1, 2] = -sin(aAngle);
	ret[2, 0] = 0.f;
	ret[2, 1] = sin(aAngle);
	ret[2, 2] = cos(aAngle);
	ret[3, 3] = 1.0f;

	return ret; // TODO: implement me
}


inline
Mat44f make_rotation_y( float aAngle ) noexcept
{

	Mat44f ret{};

	ret[0, 0] = cos(aAngle);
	ret[0, 1] = 0.f;
	ret[0, 2] = sin(aAngle);
	ret[1, 0] = 0.f;
	ret[1, 1] = 1.f;
	ret[1, 2] = 0.f;
	ret[2, 0] = -sin(aAngle);
	ret[2, 1] = 0.f;
	ret[2, 2] = cos(aAngle);
	ret[3, 3] = 1.0f;


	return ret; // TODO: implement me
}

inline
Mat44f make_rotation_z( float aAngle ) noexcept
{
	Mat44f ret{};

	for (std::size_t i=0; i<4; i++) {
		for (std::size_t j=0; j<4; j++) {
			ret[i, j] = 0;
			
		}
	}

	ret[0, 0] = cos(aAngle);
	ret[0, 1] = -sin(aAngle);
	ret[0, 2] =0.f;
	ret[1, 0] = sin(aAngle);
	ret[1, 1] = cos(aAngle);
	ret[1, 2] = 0.f;
	ret[2, 0] = 0.f;
	ret[2, 1] = 0.f;
	ret[2, 2] = 1.f;
	ret[3, 3] = 1.0f;

	return ret; // TODO: implement me
}

inline
Mat44f make_translation( Vec3f aTranslation ) noexcept
{

	Mat44f ret{};

	for (std::size_t i=0; i<4; i++) {
		for (std::size_t j=0; j<4; j++) {
			if (i == j) {
				ret[i, j] = 1;
			}
			else {
				ret[i, j] = 0;
			}
			
		}
	}

	ret[0, 3] = aTranslation[0];
	ret[1, 3] = aTranslation[1];
	ret[2, 3] = aTranslation[2];
	ret[3, 3] = 1;


	return ret; // TODO: implement me
}
inline
Mat44f make_scaling( float aSX, float aSY, float aSZ ) noexcept
{

	Mat44f ret{};

	for (std::size_t i=0; i<4; i++) {
		for (std::size_t j=0; j<4; j++) {
			ret[i, j] = 0.f;
			
		}
	}
	ret[0, 0] = aSX;
	ret[1, 1] = aSY;
	ret[2, 2] = aSZ;
	ret[3, 3] = 1;

	return ret; // TODO: implement me
}

inline
Mat44f make_perspective_projection( float aFovInRadians, float aAspect, float aNear, float aFar ) noexcept
{
	Mat44f ret{};
	for (std::size_t i=0; i<4; i++) {
		for (std::size_t j=0; j<4; j++) {
			ret[i, j] = 0.f;
			
			
		}
	}

	float const s = 1.0f / tan(aFovInRadians * 0.5f);
	float const sy = s;
	float const sx = s / aAspect;
	float const a = -(aFar + aNear) / (aFar - aNear);
	float const b = -2.f * aFar * aNear / (aFar - aNear); 

	ret[0, 0] = sx;
	ret[1, 1] = sy;
	ret[2, 2] = a;
	ret[2, 3] = b;
	ret[3, 2] = -1.f;
	ret[3, 3] = 0.f;

	return ret; // TODO: implement me
}

inline
Mat33f mat44_to_mat33( Mat44f const& aM )
{
	Mat33f ret{};

	for (std::size_t i=0; i <3; i++) {
		for (std::size_t j = 0; j <3; j++) {

			ret[i, j] = aM[i, j];


		}
	}
	return ret; // TODO: implement me
}

#endif // TRANSFORM3D_HPP_5737C400_DBBB_49FA_B38A_80BC455B1D68