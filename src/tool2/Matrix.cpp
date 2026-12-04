#include "Matrix.h"

Matrix Matrix::I;

void Matrix::Init(void)
{
	I.right = Vector(1, 0, 0);
	I.up = Vector(0, 1, 0);
	I.front = Vector(0, 0, 1);
	I.pos = Vector(0, 0, 0);
}

Matrix Matrix::Mult(Matrix &m)
{
	Matrix r = I;
	return r;
}

void Matrix::SetPos(Vector &p)
{
	pos = p;
}

#include "Module.h"

class MatrixModule : Module {
public:
	MatrixModule()
	{
		Matrix::Init();
	}
};

static MatrixModule matrixModule;
