#include "Common.h"

#include "Mat4.h"
#include "Vec3.h"
#include "Hooks.h"

void Mat4::Identity(void)
{
	x = Vec4(1, 0, 0, 0);
	y = Vec4(0, 1, 0, 0);
	z = Vec4(0, 0, 1, 0);
	w = Vec4(0, 0, 0, 1);
}

void Mat4::Transform(Vec3 &r, const Vec3 &v)
{
	r.x = Vec3(x).Dot(v);
	r.y = Vec3(y).Dot(v);
	r.z = Vec3(z).Dot(v);
}

void Mat4::RotX(Angle theta)
{
	Dist cosTheta = Cos(theta);
	Dist sinTheta = Sin(theta);
	x = Vec4(1, 0, 0, 0);
	y = Vec4(0, cosTheta, sinTheta, 0);
	z = Vec4(0, -sinTheta, cosTheta, 0);
	w = Vec4(0, 0, 0, 1);
}

void Mat4::RotY(Angle theta)
{
	Dist cosTheta = Cos(theta);
	Dist sinTheta = Sin(theta);
	x = Vec4(cosTheta, 0, -sinTheta, 0);
	y = Vec4(0, 1, 0, 0);
	z = Vec4(sinTheta, 0, cosTheta, 0);
	w = Vec4(0, 0, 0, 1);
}

void Mat4::RotZ(Angle theta)
{
	Dist cosTheta = Cos(theta);
	Dist sinTheta = Sin(theta);
	x = Vec4(cosTheta, sinTheta, 0, 0);
	y = Vec4(-sinTheta, cosTheta, 0, 0);
	z = Vec4(0, 0, 1, 0);
	w = Vec4(0, 0, 0, 1);
}

void Mat4::Scaling(Dist s)
{
	x = Vec4(s, 0, 0, 0);
	y = Vec4(0, s, 0, 0);
	z = Vec4(0, 0, s, 0);
	w = Vec4(0, 0, 0, 1);
}

void Mat4::Perspective(Dist d)
{
	x = Vec4(1, 0, 0, 0);
	y = Vec4(0, 1, 0, 0);
	z = Vec4(0, 0, 1, (Dist)-1 / d);
	w = Vec4(0, 0, 0, 0);
}

vector<Vec3> box;

static void TestMat4(void)
{
	Mat4 mat;
	mat.Identity();
	Vec3 v0 = Vec3(1,0,0);
	Vec3 v1;
	mat.Transform(v1, v0);
	mat.RotZ(Deg2Rad(-90));
	mat.Transform(v1, v0);
	mat.Scaling(3);
}

struct Mat4Test {
	Mat4Test(void)
	{
		AddHook(HT_INIT, TestMat4, HS_ANY);
	}
} mat4Test;
