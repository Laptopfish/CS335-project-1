#include "cubeMap.h"
#include "../scene/material.h"
#include "../ui/TraceUI.h"
#include "ray.h"

#include <cmath> // extra library to help with calculations
extern TraceUI *traceUI;

glm::dvec3 CubeMap::getColor(ray r) const {

  // get the direction of the ray
  glm::dvec3 dir = r.getDirection();

  // find absolute values in each direction
  double absX = fabs(dir.x);
  double absY = fabs(dir.y);
  double absZ = fabs(dir.z);

  int faceIndex;
  double u,v;

  // finds face and computes its UV coordinates
  if(absX >= absY && absX >= absZ)
  {
    // x is higher
    if(dir.x > 0)
    {
      faceIndex = 0;
      u = 0.5 + (dir.z / dir.x) * 0.5;
      v = 0.5 + (dir.y / dir.x) * 0.5;
    }
    else
    {
      faceIndex = 1;
      u = 0.5 - (dir.z / dir.x) * 0.5;
      v = 0.5 + (dir.y / -dir.x) * 0.5;
    }
  }
  else if (absY >= absX && absY >= absZ)
  {
  // Y is the higher force
  if(dir.y > 0)
  {
    faceIndex = 2;
    u = 0.5 + (dir.x / dir.y) * 0.5;
    v = 0.5 + (dir.z / dir.y) * 0.5;
  }
  else
  {
    faceIndex = 3;
    u = 0.5 + (dir.x / -dir.y) * 0.5;
    v = 0.5 - (dir.z / -dir.y) * 0.5;
  }
}
else // Neither X or Y are the higher force; Z instead
{
  if (dir.z > 0)
  {
    faceIndex = 4;
    u = 0.5 - (dir.x / dir.z) * 0.5;
    v = 0.5 + (dir.y / dir.z) * 0.5;
  }
  else
  {
    faceIndex = 5;
    u = 0.5 + (dir.x / -dir.z) * 0.5;
    v = 0.5 + (dir.y / -dir.z) * 0.5;
  }
}

// attaches the UV coordinates onto point [0,1]
u = glm::clamp(u, 0.0, 1.0);
v = glm::clamp(v, 0.0, 1.0);

// gets colors from the correct texture map
if(tMap[faceIndex])
{
  return tMap[faceIndex]->getMappedColor(glm::dvec2(u, v));
}
  return glm::dvec3(1.0, 0.0, 1.0);
}

CubeMap::CubeMap() {}

CubeMap::~CubeMap() {}

void CubeMap::setNthMap(int n, TextureMap *m) {
  if (m != tMap[n].get())
    tMap[n].reset(m);
}
