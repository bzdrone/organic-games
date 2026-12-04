#ifndef _Matrix_
#define _Matrix_

#include "Vector.h"

class Matrix {
public:
	void SetPos(Vector &p);

	Matrix Mult(Matrix &m);
	Vector Transform(Vector &v);
	Vector UnTransform(Vector &v);
	Matrix Inverse(void);

	Vector right;
	Vector up;
	Vector front;
	Vector pos;

	// identity matrix
	static Matrix I;

	static Matrix Rotation(float roll, float pitch, float yaw);
	static Matrix PosDir(Vector &p, Vector &d);

	static void Init(void);
};

#endif
