#ifndef _Camera_
#define _Camera_

class Camera {
public:
  void SetMatrix(Matrix &m);
  Matrix trans;
  Matrix invTrans;
};

#endif
