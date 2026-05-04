#include "Matrix4.h"
#include <assert.h>
#include <string>
#include <numbers>

namespace WhattaEngine
{
	Matrix4::Matrix4()
		: m_11(1.0f), m_12(0.0f), m_13(0.0f), m_14(0.0f), 
		m_21(0.0f), m_22(1.0f), m_23(0.0f), m_24(0.0f),
		m_31(0.0f), m_32(0.0f), m_33(1.0f), m_34(0.0f),
		m_41(0.0f), m_42(0.0f), m_43(0.0f), m_44(1.0f)
	{
	}

	Matrix4::Matrix4(float i_11, float i_12, float i_13, float i_14, float i_21,
		float i_22, float i_23, float i_24, float i_31, float i_32, float i_33,
		float i_34, float i_41, float i_42, float i_43, float i_44)
		: m_11(i_11), m_12(i_12), m_13(i_13), m_14(i_14),
		m_21(i_21), m_22(i_22), m_23(i_23), m_24(i_24),
		m_31(i_31), m_32(i_32), m_33(i_33), m_34(i_34),
		m_41(i_41), m_42(i_42), m_43(i_43), m_44(i_44)
	{
	}

	Matrix4::Matrix4(const Matrix4& i_other)
	{
		*this = i_other;
	}

	Matrix4& Matrix4::operator=(const Matrix4& i_other)
	{
		if (this != &i_other)
		{
			std::memcpy(this, &i_other, sizeof(Matrix4));
		}
		return *this;
	}

	Matrix4 Matrix4::operator*(Matrix4& i_other)
	{
		Multiply(i_other, *this);
		return *this;
	}
	
	Vector4 Matrix4::TransformNormalRV(const Vector4& i_Normal) const
	{
		return i_Normal;
	}
	Vector4 Matrix4::TransformNormalCV(const Vector4& i_Normal) const
	{
		return i_Normal;
	}
	
	Vector4 Matrix4::Row(size_t i_row) const
	{
		switch (i_row)
		{
		case 0:
			return Vector4(m_11, m_12, m_13, m_14);
			break;
		case 1:
			return Vector4(m_21, m_22, m_23, m_24);
			break;
		case 2:
			return Vector4(m_31, m_32, m_33, m_34);
			break;
		case 3:
			return Vector4(m_41, m_42, m_43, m_44);
			break;
		}
		return Vector4(0.0f, 0.0f, 0.0f, 0.0f);
	}

	Vector4 Matrix4::Col(size_t i_col) const
	{
		switch (i_col)
		{
		case 0:
			return Vector4(m_11, m_21, m_31, m_41);
			break;
		case 1:
			return Vector4(m_12, m_22, m_32, m_42);
			break;
		case 2:
			return Vector4(m_13, m_23, m_33, m_43);
			break;
		case 3:
			return Vector4(m_14, m_24, m_34, m_44);
			break;
		}
		return Vector4(0.0f, 0.0f, 0.0f, 0.0f);
	}
	
	Matrix4 Matrix4::CreateIdentity(void)
	{
		return Matrix4();
	}
	
	Matrix4 Matrix4::CreateScale(float i_scaleX, float i_scaleY, float i_scaleZ)
	{
		return Matrix4(i_scaleX, 0.0f, 0.0f, 0.0f,
			0.0f, i_scaleY, 0.0f, 0.0f,
			0.0f, 0.0f, i_scaleZ, 0.0f,
			0.0f, 0.0f, 0.0f, 1.0f);
	}
	
	Matrix4 Matrix4::CreateXRotationRV(float i_RotationRadians)
	{
		float cosValue = cosf(i_RotationRadians);
		float sinValue = sinf(i_RotationRadians);
		return Matrix4(1.0f, 0.0f, 0.0f, 0.0f,
			0.0f, cosValue, sinValue, 0.0f,
			0.0f, -sinValue, cosValue, 0.0f,
			0.0f, 0.0f, 0.0f, 1.0f);
	}

	Matrix4 Matrix4::CreateYRotationRV(float i_RotationRadians)
	{
		float cosValue = cosf(i_RotationRadians);
		float sinValue = sinf(i_RotationRadians);
		return Matrix4(cosValue, 0.0f, -sinValue, 0.0f,
			0.0f, 1.0f, 0.0f, 0.0f,
			sinValue, 0.0f, cosValue, 0.0f,
			0.0f, 0.0f, 0.0f, 1.0f);
	}

	Matrix4 Matrix4::CreateZRotationRV(float i_RotationRadians)
	{
		float cosValue = cosf(i_RotationRadians);
		float sinValue = sinf(i_RotationRadians);
		return Matrix4(cosValue, sinValue, 0.0f, 0.0f,
			-sinValue, cosValue, 0.0f, 0.0f,
			0.0f, 0.0f, 1.0f, 0.0f,
			0.0f, 0.0f, 0.0f, 1.0f);
	}
	
	Matrix4 Matrix4::CreateTranslationRV(float i_transX, float i_transY, float i_transZ)
	{
		Matrix4 temp = CreateIdentity();
		temp.m_14 = i_transX;
		temp.m_24 = i_transY;
		temp.m_34 = i_transZ;
		return temp;
	}
	
	inline Matrix4 Matrix4::CreateTranslationRV(const Vector3& i_trans)
	{
		return CreateTranslationRV(i_trans.m_x, i_trans.m_y, i_trans.m_z);
	}
	
	Matrix4 Matrix4::CreateXRotationCV(float i_RotationRadians)
	{
		return CreateXRotationRV(i_RotationRadians).GetTranspose();
	}
	
	Matrix4 Matrix4::CreateYRotationCV(float i_RotationRadians)
	{
		return CreateYRotationRV(i_RotationRadians).GetTranspose();
	}
	
	Matrix4 Matrix4::CreateZRotationCV(float i_RotationRadians)
	{
		return CreateZRotationRV(i_RotationRadians).GetTranspose();
	}
	
	Matrix4 Matrix4::CreateTranslationCV(float i_transX, float i_transY, float i_transZ)
	{
		return CreateTranslationRV(i_transX, i_transY, i_transZ).GetTranspose();
	}
	
	inline Matrix4 Matrix4::CreateTranslationCV(const Vector3& i_trans)
	{
		return CreateTranslationRV(i_trans.m_x, i_trans.m_y, i_trans.m_z).GetTranspose();
	}
	
	void Matrix4::Invert(void)
	{
		*this = this->GetInverse();
	}
	
	Matrix4 Matrix4::GetInverse(void) const
	{
		Matrix4 invert;
		InverseSSE(invert);
		return invert;
	}
	
	void Matrix4::GetInverse(Matrix4& o_out) const
	{
		o_out = GetInverse();
	}
	
	Matrix4 Matrix4::GetInverseRotTransCV() const
	{
		Matrix4 result;

		result.m_11 = m_11;
		result.m_12 = m_21;
		result.m_13 = m_31;
		result.m_14 = 0.0f;

		result.m_21 = m_12;
		result.m_22 = m_22;
		result.m_23 = m_32;
		result.m_24 = 0.0f;

		result.m_31 = m_13;
		result.m_32 = m_23;
		result.m_33 = m_33;
		result.m_34 = 0.0f;

		result.m_41 = -(m_41 * result.m_11 + m_42 * result.m_21 + m_43 * result.m_31);
		result.m_42 = -(m_41 * result.m_12 + m_42 * result.m_22 + m_43 * result.m_32);
		result.m_43 = -(m_41 * result.m_13 + m_42 * result.m_23 + m_43 * result.m_33);
		result.m_44 = 1.0f;

		return result;
	}
	
	Matrix4 Matrix4::GetInverseRotTransRV() const
	{
		Matrix4 result;

		result.m_11 = m_11;
		result.m_12 = m_12;
		result.m_13 = m_13;
		result.m_14 = 0.0f;

		result.m_21 = m_21;
		result.m_22 = m_22;
		result.m_23 = m_23;
		result.m_24 = 0.0f;

		result.m_31 = m_31;
		result.m_32 = m_32;
		result.m_33 = m_33;
		result.m_34 = 0.0f;

		result.m_41 = -(m_14 * m_11 + m_24 * m_21 + m_34 * m_31);
		result.m_42 = -(m_14 * m_12 + m_24 * m_22 + m_34 * m_32);
		result.m_43 = -(m_14 * m_13 + m_24 * m_23 + m_34 * m_33);
		result.m_44 = 1.0f;

		return result;
	}
	
	void Matrix4::Transpose(void)
	{
		std::swap(m_12, m_21);
		std::swap(m_13, m_31);
		std::swap(m_14, m_41);

		std::swap(m_23, m_32);
		std::swap(m_24, m_42);

		std::swap(m_34, m_43);
	}
	
	Matrix4 Matrix4::GetTranspose(void) const
	{
		Matrix4 result;
		
		result.m_11 = m_11;
		result.m_12 = m_21;
		result.m_13 = m_31;
		result.m_14 = m_41;
		
		result.m_21 = m_12;
		result.m_22 = m_22;
		result.m_23 = m_32;
		result.m_24 = m_42;
		
		result.m_31 = m_13;
		result.m_32 = m_23;
		result.m_33 = m_33;
		result.m_34 = m_43;
		
		result.m_41 = m_14;
		result.m_42 = m_24;
		result.m_43 = m_34;
		result.m_44 = m_44;
		
		return result;
	}

	void Matrix4::GetTranspose(Matrix4& o_out) const
	{
		o_out.m_11 = m_11;
		o_out.m_12 = m_21;
		o_out.m_13 = m_31;
		o_out.m_14 = m_41;
		
		o_out.m_21 = m_12;
		o_out.m_22 = m_22;
		o_out.m_23 = m_32;
		o_out.m_24 = m_42;

		o_out.m_31 = m_13;
		o_out.m_32 = m_23;
		o_out.m_33 = m_33;
		o_out.m_34 = m_43;

		o_out.m_41 = m_14;
		o_out.m_42 = m_24;
		o_out.m_43 = m_34;
		o_out.m_44 = m_44;
	}
	
	void Matrix4::Multiply(const Matrix4& i_other, Matrix4& o_out) const
	{
		MultiplyInt(i_other, o_out);
	}

	Vector4 Matrix4::MultiplyLeft(const Vector4& i_Vector) const
	{
		return Vector4(i_Vector.GetXPosition() * m_11 + i_Vector.GetYPosition() * m_12 + 
			i_Vector.GetZ() * m_13 + i_Vector.GetW() * m_14,
			i_Vector.GetXPosition() * m_21 + i_Vector.GetYPosition() * m_22 +
			i_Vector.GetZ() * m_23 + i_Vector.GetW() * m_24,
			i_Vector.GetXPosition() * m_31 + i_Vector.GetYPosition() * m_32 +
			i_Vector.GetZ() * m_33 + i_Vector.GetW() * m_34, 
			i_Vector.GetXPosition() * m_41 + i_Vector.GetYPosition() * m_42 +
			i_Vector.GetZ() * m_43 + i_Vector.GetW() * m_44);
	}
	Vector4 Matrix4::MultiplyRight(const Vector4& i_Vector) const
	{
		return Vector4(i_Vector.GetXPosition() * m_11 + i_Vector.GetYPosition() * m_21 +
			i_Vector.GetZ() * m_31 + i_Vector.GetW() * m_41,
			i_Vector.GetXPosition() * m_12 + i_Vector.GetYPosition() * m_22 +
			i_Vector.GetZ() * m_32 + i_Vector.GetW() * m_42,
			i_Vector.GetXPosition() * m_13 + i_Vector.GetYPosition() * m_23 +
			i_Vector.GetZ() * m_33 + i_Vector.GetW() * m_43,
			i_Vector.GetXPosition() * m_14 + i_Vector.GetYPosition() * m_24 +
			i_Vector.GetZ() * m_34 + i_Vector.GetW() * m_44);
	}

	void Matrix4::MultiplyInt(const Matrix4& i_other, Matrix4& o_out) const
	{
		o_out = Matrix4(
		m_11 * i_other.m_11 + m_12 * i_other.m_21 + m_13 * i_other.m_31 + m_14 * i_other.m_41,
		m_11 * i_other.m_12 + m_12 * i_other.m_22 + m_13 * i_other.m_32 + m_14 * i_other.m_42,
		m_11 * i_other.m_13 + m_12 * i_other.m_23 + m_13 * i_other.m_33 + m_14 * i_other.m_43,
		m_11 * i_other.m_14 + m_12 * i_other.m_24 + m_13 * i_other.m_34 + m_14 * i_other.m_44,
			
		m_21* i_other.m_11 + m_22 * i_other.m_21 + m_23 * i_other.m_31 + m_24 * i_other.m_41,
		m_21* i_other.m_12 + m_22 * i_other.m_22 + m_23 * i_other.m_32 + m_24 * i_other.m_42,
		m_21* i_other.m_13 + m_22 * i_other.m_23 + m_23 * i_other.m_33 + m_24 * i_other.m_43,
		m_21* i_other.m_14 + m_22 * i_other.m_24 + m_23 * i_other.m_34 + m_24 * i_other.m_44, 
			
		m_31* i_other.m_11 + m_32 * i_other.m_21 + m_33 * i_other.m_31 + m_34 * i_other.m_41,
		m_31* i_other.m_12 + m_32 * i_other.m_22 + m_33 * i_other.m_32 + m_34 * i_other.m_42,
		m_31* i_other.m_13 + m_32 * i_other.m_23 + m_33 * i_other.m_33 + m_34 * i_other.m_43,
		m_31* i_other.m_14 + m_32 * i_other.m_24 + m_33 * i_other.m_34 + m_34 * i_other.m_44, 
			
		m_41* i_other.m_11 + m_42 * i_other.m_21 + m_43 * i_other.m_31 + m_44 * i_other.m_41,
		m_41* i_other.m_12 + m_42 * i_other.m_22 + m_43 * i_other.m_32 + m_44 * i_other.m_42,
		m_41* i_other.m_13 + m_42 * i_other.m_23 + m_43 * i_other.m_33 + m_44 * i_other.m_43,
		m_41* i_other.m_14 + m_42 * i_other.m_24 + m_43 * i_other.m_34 + m_44 * i_other.m_44);
	}
	
	void Matrix4::InverseSSE(Matrix4& o_out) const
	{
		float m[16] = {
			m_11, m_12, m_13, m_14,
			m_21, m_22, m_23, m_24,
			m_31, m_32, m_33, m_34,
			m_41, m_42, m_43, m_44
		};

		float invertOutput[16];
		float determinant;

		invertOutput[0] = m[5] * m[10] * m[15] -
			m[5] * m[11] * m[14] -
			m[9] * m[6] * m[15] +
			m[9] * m[7] * m[14] +
			m[13] * m[6] * m[11] -
			m[13] * m[7] * m[10];

		invertOutput[4] = -m[4] * m[10] * m[15] +
			m[4] * m[11] * m[14] +
			m[8] * m[6] * m[15] -
			m[8] * m[7] * m[14] -
			m[12] * m[6] * m[11] +
			m[12] * m[7] * m[10];

		invertOutput[8] = m[4] * m[9] * m[15] -
			m[4] * m[11] * m[13] -
			m[8] * m[5] * m[15] +
			m[8] * m[7] * m[13] +
			m[12] * m[5] * m[11] -
			m[12] * m[7] * m[9];

		invertOutput[12] = -m[4] * m[9] * m[14] +
			m[4] * m[10] * m[13] +
			m[8] * m[5] * m[14] -
			m[8] * m[6] * m[13] -
			m[12] * m[5] * m[10] +
			m[12] * m[6] * m[9];

		invertOutput[1] = -m[1] * m[10] * m[15] +
			m[1] * m[11] * m[14] +
			m[9] * m[2] * m[15] -
			m[9] * m[3] * m[14] -
			m[13] * m[2] * m[11] +
			m[13] * m[3] * m[10];

		invertOutput[5] = m[0] * m[10] * m[15] -
			m[0] * m[11] * m[14] -
			m[8] * m[2] * m[15] +
			m[8] * m[3] * m[14] +
			m[12] * m[2] * m[11] -
			m[12] * m[3] * m[10];

		invertOutput[9] = -m[0] * m[9] * m[15] +
			m[0] * m[11] * m[13] +
			m[8] * m[1] * m[15] -
			m[8] * m[3] * m[13] -
			m[12] * m[1] * m[11] +
			m[12] * m[3] * m[9];

		invertOutput[13] = m[0] * m[9] * m[14] -
			m[0] * m[10] * m[13] -
			m[8] * m[1] * m[14] +
			m[8] * m[2] * m[13] +
			m[12] * m[1] * m[10] -
			m[12] * m[2] * m[9];

		invertOutput[2] = m[1] * m[6] * m[15] -
			m[1] * m[7] * m[14] -
			m[5] * m[2] * m[15] +
			m[5] * m[3] * m[14] +
			m[13] * m[2] * m[7] -
			m[13] * m[3] * m[6];

		invertOutput[6] = -m[0] * m[6] * m[15] +
			m[0] * m[7] * m[14] +
			m[4] * m[2] * m[15] -
			m[4] * m[3] * m[14] -
			m[12] * m[2] * m[7] +
			m[12] * m[3] * m[6];

		invertOutput[10] = m[0] * m[5] * m[15] -
			m[0] * m[7] * m[13] -
			m[4] * m[1] * m[15] +
			m[4] * m[3] * m[13] +
			m[12] * m[1] * m[7] -
			m[12] * m[3] * m[5];

		invertOutput[14] = -m[0] * m[5] * m[14] +
			m[0] * m[6] * m[13] +
			m[4] * m[1] * m[14] -
			m[4] * m[2] * m[13] -
			m[12] * m[1] * m[6] +
			m[12] * m[2] * m[5];

		invertOutput[3] = -m[1] * m[6] * m[11] +
			m[1] * m[7] * m[10] +
			m[5] * m[2] * m[11] -
			m[5] * m[3] * m[10] -
			m[9] * m[2] * m[7] +
			m[9] * m[3] * m[6];

		invertOutput[7] = m[0] * m[6] * m[11] -
			m[0] * m[7] * m[10] -
			m[4] * m[2] * m[11] +
			m[4] * m[3] * m[10] +
			m[8] * m[2] * m[7] -
			m[8] * m[3] * m[6];

		invertOutput[11] = -m[0] * m[5] * m[11] +
			m[0] * m[7] * m[9] +
			m[4] * m[1] * m[11] -
			m[4] * m[3] * m[9] -
			m[8] * m[1] * m[7] +
			m[8] * m[3] * m[5];

		invertOutput[15] = m[0] * m[5] * m[10] -
			m[0] * m[6] * m[9] -
			m[4] * m[1] * m[10] +
			m[4] * m[2] * m[9] +
			m[8] * m[1] * m[6] -
			m[8] * m[2] * m[5];

		determinant = m[0] * invertOutput[0] + m[1] * invertOutput[4] + m[2] * invertOutput[8] + m[3] * invertOutput[12];
		assert(determinant != 0.0f);
		determinant = 1.0f / determinant;

		for (int i = 0; i < 16; i++)
		{
			((float*)&o_out)[i] = invertOutput[i] * determinant;
		}
	}

	Vector4 operator*(const Matrix4& i_mtx, const Vector4& i_vec)
	{
		return i_mtx.MultiplyRight(i_vec);
	}

	Vector4 operator*(const Vector4& i_vec, const Matrix4& i_mtx)
	{
		return i_mtx.MultiplyLeft(i_vec);
	}

	bool operator==(const Matrix4& i_other, const Matrix4& i_other2)
	{
		return (i_other.Row(0) == i_other2.Row(0) && i_other.Row(1) == i_other2.Row(1) &&
			i_other.Row(2) == i_other2.Row(2) && i_other.Row(3) == i_other2.Row(3));
	}
	
	void TestMatrix4()
	{
		Matrix4 identity = Matrix4::CreateIdentity();
		Vector4 vector(1, 2, 3, 1);
		Vector4 result = identity.MultiplyRight(vector);
		assert(result == vector);

		Matrix4 scale = Matrix4::CreateScale(2, 3, 4);
		Vector4 reScale = scale.MultiplyRight(Vector4(1, 1, 1, 1));
		assert(reScale == Vector4(2, 3, 4, 1));

		Matrix4 m(1, 2, 3, 4,
			5, 6, 7, 8,
			9, 10, 11, 12,
			13, 14, 15,16
		);

		Matrix4 transpose = m.GetTranspose();
		assert(transpose.Row(0) == Vector4(1, 5, 9, 13));
		assert(transpose.Row(1) == Vector4(2, 6, 10, 14));

		Matrix4 A = Matrix4::CreateScale(2, 2, 2);
		Matrix4 B = Matrix4::CreateTranslationCV(1, 2, 3);

		Matrix4 A_temp = A;

		Matrix4 C = A_temp * B;
		Matrix4 C_Expected;
		A.Multiply(B, C_Expected);
		assert(C == C_Expected);

		Matrix4 temp = Matrix4::CreateTranslationCV(5, 0, 0);
		Matrix4 temp_inverse = temp.GetInverse();
		Matrix4 value;
		temp.Multiply(temp_inverse, value);
		assert(fabs(value.Row(0).GetXPosition() - 1.0f) < 0.001f);
		assert(fabs(value.Row(1).GetYPosition() - 1.0f) < 0.001f);
		assert(fabs(value.Row(2).GetZ() - 1.0f) < 0.001f);
		assert(fabs(value.Row(3).GetW() - 1.0f) < 0.001f);
	}
}
