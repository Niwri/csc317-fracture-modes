#include "per_vertex_normals.h"
#include "triangle_area_normal.h"
#include <vector>

void per_vertex_normals(
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & F,
  Eigen::MatrixXd & N)
{
  N = Eigen::MatrixXd::Zero(V.rows(),3);
  ////////////////////////////////////////////////////////////////////////////
  // Add your code here:
  ////////////////////////////////////////////////////////////////////////////
  for(int i = 0; i < F.rows(); i++) {
    Eigen::RowVector3d normal = triangle_area_normal(V.row(F(i, 0)), V.row(F(i, 1)), V.row(F(i, 2)));
    
    for(int j = 0; j < F.cols(); j++)
      N.row(F(i, j)) += normal;
  }

  for(int i = 0; i < N.rows(); i++) 
    N.row(i).normalize();
  
}
