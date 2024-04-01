#ifndef __SHAPE_H__
#define __SHAPE_H__

class Shape {
protected:
  Shape() {};

public:
  virtual ~Shape() {};
  virtual void init() = 0;
  virtual void draw() = 0;
};

#endif
