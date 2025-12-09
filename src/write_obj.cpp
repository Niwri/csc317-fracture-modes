#include "write_obj.h"
#include <fstream>
#include <cassert>
#include <iostream>

bool write_obj(
  const std::string & filename,
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & F,
  const Eigen::MatrixXd & UV,
  const Eigen::MatrixXi & UF,
  const Eigen::MatrixXd & NV,
  const Eigen::MatrixXi & NF)
{
  assert((F.size() == 0 || F.cols() == 3 || F.cols() == 4) && "F must have 3 or 4 columns");
  ////////////////////////////////////////////////////////////////////////////
  // Add your code here:
  ////////////////////////////////////////////////////////////////////////////
  std::ofstream objFile(filename);
  if(!objFile.is_open())
    return false;
    
  for(int i = 0; i < V.rows(); i++)
    objFile << "v " << V(i, 0) << " " << V(i, 1) << " " << V(i, 2) << std::endl;
  
  for(int i = 0; i < NV.rows(); i++)
    objFile << "vn " << NV(i, 0) << " " << NV(i, 1) << " " << NV(i, 2) << std::endl;

  for(int i = 0; i < UV.rows(); i++)
    objFile << "vt " << UV(i, 0) << " " << UV(i, 1) << std::endl;

  for(int i = 0; i < F.rows(); i++) {
    objFile << "f "; 
    for(int j = 0; j < F.cols(); j++)
      objFile << F(i, j)+1 << "/" << UF(i, j)+1 << "/" << NF(i, j)+1 << " ";
    objFile << std::endl;
  }

  std::cout << std::endl;
  objFile.close();
  return true;
}
