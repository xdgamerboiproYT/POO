#include <cassert>
#include <iostream>
#include <math.h>
using namespace std;
//#include "Segment2.h"


#include "Point2.h"
#include "Vector2.h"

/*
void test() {
  Point2 o1(1, 1), o2(4, 5), o3(2, 2), o4(3, 2), o10;
  Vector2 d1(3, 4), d2(3, 4), d3(1, 2), d4(1, 2);
  Segment2 s1(o1, d1), s2(o2, d2), s3(o3, d3), s4(o4, d4);
  IntersectionStatus status;

  status = s1.intersect(s2, o10);
  assert((status == COLINEAR_INTERSECTING && o10.getX() == 4 && o10.getY() == 5) &&
         "s1 and s2 should be intersecting at (4, 5)");
  status = s1.intersect(s3, o10);
  assert((status == POINT && o10.getX() == 2.5 && o10.getY() == 3) &&
         "s1 and s3 should be intersecting at (2.5, 3)");
  status = s1.intersect(s4, o10);
  assert((status == NON_INTERSECTING) && "s1 and s4 should not be intersecting and aren't parallel, nor collinear.");
  status = s3.intersect(s4, o10);
  assert((status == PARALLEL_NON_INTERSECTING) && "s1 and s4 should not be intersecting and are parallel.");

std::cout << "Test completed successfully !" << std::endl;
}
*/

  

//test()
int main() {
    Point2 p1(2, 3);
    Point2 p2(1, 4);
    Point2 p3 = p1.add_Point(p2);

    Vector2 v1(2,3);
    Vector2 v2(3,2);
    float variab = 3;

    p1.affichage();
    p2.affichage();
    p3.affichage();
    cout << v1.norm() <<endl;
    cout << v1.cross(v2) << endl;
    cout << v1.dot(v2) << endl;

    Vector2 tmp = v1.dot_scalar(variab);
    cout << "(" << tmp.getX() << ", " << tmp.getY() << ")" << endl;
    
    Vector2 neg = v1.negate();
    cout << "(" << neg.getX() << ", " << neg.getY() << ")" << endl;
    return 0;
}