#include "sphere.h"
#include <iostream>
#include <cmath>
#include <igl/PI.h>

void sphere(
  const int num_faces_u,
  const int num_faces_v,
  Eigen::MatrixXd & V,
  Eigen::MatrixXi & F,
  Eigen::MatrixXd & UV,
  Eigen::MatrixXi & UF,
  Eigen::MatrixXd & NV,
  Eigen::MatrixXi & NF)
{
  ////////////////////////////////////////////////////////////////////////////
  // Add your code here:
  ////////////////////////////////////////////////////////////////////////////
  int layerFaceNum = 32;
  int numLayers = 32;
  double radius = 0.5;

  double centerX = 0, centerY = 0, centerZ = 0;


  double angleHeightInc = igl::PI / numLayers;
  double angleInc = 2 * igl::PI / layerFaceNum; 

  V.resize(layerFaceNum * (numLayers + 1), 3);
  NV.resize(layerFaceNum * (numLayers + 1), 3);
  UV.resize((layerFaceNum+2) * (numLayers + 1), 2);
  for(int i = 0; i <= numLayers; i++) {
    double currRadius = radius * sin(angleHeightInc * i);
    double y = centerY + radius * cos(angleHeightInc * i);
    for(int j = 0; j < layerFaceNum; j++) {
      double currAngle = angleInc * j;
      double x = currRadius * cos(currAngle) + centerX;
      double z = currRadius * sin(currAngle) + centerZ;
      V.row(i * layerFaceNum + j) = Eigen::RowVector3d(x, y, z);
      NV.row(i * layerFaceNum + j) = Eigen::RowVector3d(x - centerX, y - centerY, z - centerZ);
    }
  }
  int vertexIndex = 0;
  for(int i = 0; i <= numLayers; i++) {
    double v = (igl::PI - acos((V(i * layerFaceNum, 1) - centerY) / radius)) / igl::PI;
    for(int j = 0; j < layerFaceNum; j++) {
      double u = (igl::PI + atan2(V(i * layerFaceNum + j, 2) - centerZ, V(i * layerFaceNum + j, 0) - centerX)) / (2 * igl::PI);
      UV.row(vertexIndex++) = Eigen::Vector2d(u, v);
      if(u == 1)
        UV.row(vertexIndex++) = Eigen::Vector2d(0, v);
    }
    if(i == 0)
      UV.row(vertexIndex++) = Eigen::Vector2d(0.5, v);

    UV.row(vertexIndex++) = Eigen::Vector2d(0.5, v);

  }

  F.resize(layerFaceNum * numLayers, 4);
  NF.resize(layerFaceNum * numLayers, 4);
  UF.resize(layerFaceNum * numLayers, 4);
  int faceIndex = 0;
  for(int j = 0; j < numLayers; j++) {
    for(int i = 0, uCounter = 0; i < layerFaceNum; i++, uCounter++) {
      
      if(UV(j*(layerFaceNum+2) + uCounter, 0) == 1.0)
        uCounter += 1;
      F.row(j*layerFaceNum + i) = Eigen::Vector4i(j*layerFaceNum + i, j*layerFaceNum + (i+1)%layerFaceNum, (j+1)*layerFaceNum + (i+1)%layerFaceNum, (j+1)*layerFaceNum + i);
      NF.row(j*layerFaceNum + i) = Eigen::Vector4i(j*layerFaceNum + i, j*layerFaceNum + (i+1)%layerFaceNum, (j+1)*layerFaceNum + (i+1)%layerFaceNum, (j+1)*layerFaceNum + i);
      UF.row(j*layerFaceNum + i) = Eigen::Vector4i(j*(layerFaceNum+2) + uCounter, j*(layerFaceNum+2) + (uCounter+1)%(layerFaceNum+2), (j+1)*(layerFaceNum+2) + (uCounter+1)%(layerFaceNum+2), (j+1)*(layerFaceNum+2) + uCounter);
      
      
    }
    std::cout << std::endl;
  }
  
}
