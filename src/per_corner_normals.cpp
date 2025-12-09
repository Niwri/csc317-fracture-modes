#include "per_corner_normals.h"
#include "triangle_area_normal.h"
// Hint:
#include "vertex_triangle_adjacency.h"
#include <iostream>
#include <vector>
#include <igl/PI.h>

void per_corner_normals(
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & F,
  const double corner_threshold,
  Eigen::MatrixXd & N)
{
  N = Eigen::MatrixXd::Zero(F.rows()*3,3);
  ////////////////////////////////////////////////////////////////////////////
  // Add your code here:
  ////////////////////////////////////////////////////////////////////////////

  std::vector<std::vector<Eigen::RowVector3d>> C(V.rows(), std::vector<Eigen::RowVector3d>());
  for(int i = 0; i < F.rows(); i++) {
    Eigen::RowVector3d normal = triangle_area_normal(V.row(F(i, 0)), V.row(F(i, 1)), V.row(F(i, 2)));
    for(int j = 0; j < 3; j++) {
      N.row(i*3 + j) = normal;
      C[F(i, j)].push_back(normal);
    }
  }

  for(int i = 0; i < F.rows(); i++) {
  
    for(int j = 0; j < 3; j++) {
      bool crossFlag = false;
      for(int k = 0; k < C[F(i, j)].size()-1 && !crossFlag; k++) 
        for(int l = k+1; l < C[F(i, j)].size() && !crossFlag; l++) 
          crossFlag = C[F(i, j)][k].normalized().dot(C[F(i, j)][l].normalized()) >= cos(corner_threshold * igl::PI / 180.0);

          
      if(crossFlag)
        continue;

      Eigen::RowVector3d avgNormal = Eigen::RowVector3d::Zero();
      std::cout << "Test" << std::endl;
      for(Eigen::RowVector3d currNormal : C[F(i, j)]) 
        avgNormal += currNormal;
      
      N.row(i*3 + j) = avgNormal;
    }
  
  }

  for(int i = 0; i < N.rows(); i++) 
    N.row(i).normalize();
 

}
