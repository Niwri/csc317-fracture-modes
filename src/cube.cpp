#include "cube.h"

void cube(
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

  ////Hint:
  V.resize(8,3);
  F.resize(6,4);
  UV.resize(14,2);
  UF.resize(6,4);
  NV.resize(6,3);
  NF.resize(6,4);

  int vertexIndex = 0;
  int faceIndex = 0;
  for(int i = 0; i < 2; i+=1)
    for(int j = 0; j < 2; j+=1)
      for(int k = 0; k < 2; k+=1)
        V.row(vertexIndex++) = Eigen::RowVector3d(i, j, k);
  // (-1, -1, -1) (-1, -1, 1) (-1, 1, -1) (-1, 1, 1) 
  // (1, -1, -1) (1, -1, 1) (1, 1, -1) (1 1 1)
  F.row(faceIndex++) = Eigen::RowVector4i(0, 2, 3, 1);
  F.row(faceIndex++) = Eigen::RowVector4i(2, 6, 7, 3);
  F.row(faceIndex++) = Eigen::RowVector4i(0, 4, 6, 2);
  F.row(faceIndex++) = Eigen::RowVector4i(3, 7, 5, 1);
  F.row(faceIndex++) = Eigen::RowVector4i(6, 4, 5, 7);
  F.row(faceIndex++) = Eigen::RowVector4i(4, 0, 1, 5);
  
  vertexIndex = 0;
  faceIndex = 0;
  for(int i = -1; i < 2; i += 2) {
    NV.row(vertexIndex++) = Eigen::RowVector3d(i, 0, 0);
    NV.row(vertexIndex++) = Eigen::RowVector3d(0, i, 0);
    NV.row(vertexIndex++) = Eigen::RowVector3d(0, 0, i);
  } // (x, y, z)+ [0-2] (x, y, z)- [3-5]
  NF.row(faceIndex++) = Eigen::RowVector4i(0, 0, 0, 0); // Negative x
  NF.row(faceIndex++) = Eigen::RowVector4i(4, 4, 4, 4); // Positive y (top)
  NF.row(faceIndex++) = Eigen::RowVector4i(2, 2, 2, 2); // Negative z
  NF.row(faceIndex++) = Eigen::RowVector4i(5, 5, 5, 5); // Postive z 
  NF.row(faceIndex++) = Eigen::RowVector4i(3, 3, 3, 3); // Positive x
  NF.row(faceIndex++) = Eigen::RowVector4i(1, 1, 1, 1); // Negative y (bottom)

  vertexIndex = 0;
  faceIndex = 0;
  // Left-most texture face (0, 1, 2, 3) (Neg x)
  UV.row(vertexIndex++) = Eigen::RowVector2d(1.0, 0.25);
  UV.row(vertexIndex++) = Eigen::RowVector2d(1.0, 0.5);
  UV.row(vertexIndex++) = Eigen::RowVector2d(0.75, 0.5);
  UV.row(vertexIndex++) = Eigen::RowVector2d(0.75, 0.25);
  UF.row(faceIndex++) = Eigen::RowVector4i(1, 2, 3, 0);

  // Middle-left texture face (3, 2, 5, 4) (Pos y)
  UV.row(vertexIndex++) = Eigen::RowVector2d(0.5, 0.25);
  UV.row(vertexIndex++) = Eigen::RowVector2d(0.5, 0.5);
  UF.row(faceIndex++) = Eigen::RowVector4i(2, 5, 4, 3);

  // Top-most texture face (2, 6, 7, 5) (Neg z)
  UV.row(vertexIndex++) = Eigen::RowVector2d(0.75, 0.75);
  UV.row(vertexIndex++) = Eigen::RowVector2d(0.5, 0.75);
  UF.row(faceIndex++) = Eigen::RowVector4i(6, 7, 5, 2);

  // Bottom-most texture face (8, 3, 4, 9) (Pos z)
  UV.row(vertexIndex++) = Eigen::RowVector2d(0.75, 0.0);
  UV.row(vertexIndex++) = Eigen::RowVector2d(0.5, 0.0);
  UF.row(faceIndex++) = Eigen::RowVector4i(3, 4, 9, 8);

  // Middle-right texture face (4, 5, 10, 11) (Pos x)
  UV.row(vertexIndex++) = Eigen::RowVector2d(0.25, 0.5);
  UV.row(vertexIndex++) = Eigen::RowVector2d(0.25, 0.25);
  UF.row(faceIndex++) = Eigen::RowVector4i(5, 10, 11, 4);
  
  // Right-most texture face (11, 10, 13, 12) (Neg y)
  UV.row(vertexIndex++) = Eigen::RowVector2d(0.0, 0.25);
  UV.row(vertexIndex++) = Eigen::RowVector2d(0.0, 0.5);
  UF.row(faceIndex++) = Eigen::RowVector4i(10, 13, 12, 11);


  
}