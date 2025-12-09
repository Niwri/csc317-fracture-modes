#include "cube.h"
#include "sphere.h"
#include "write_obj.h"
#include "set_texture_from_png.h"
#include <igl/readOBJ.h>
#include <igl/get_seconds.h>
#include <igl/opengl/glfw/Viewer.h>
#include <Eigen/Core>
#include <vector>
#include <iostream>
#include <memory>
#include <limits>
#include <functional>
#include <string>

int main(int argc, char * argv[])
{

  Eigen::MatrixXd V,UV,NV;
  Eigen::MatrixXi F,UF,NF;
  const double delta_t = 1.0/30.0; // 30 FPS

  if(argc < 0) {
    std::cout << "First argument must be an object file" << std::endl;
    exit(-1);
  }
  std::string object_file = argv[1];
  std::string suffix = ".obj";
  if (object_file.size() >= suffix.size() && object_file.compare(object_file.size() - suffix.size(), suffix.size(), suffix) == 0) {
    std::cout << "First argument must be an object file" << std::endl;
    exit(-1);
  }

  igl::readOBJ(object_file,V,UV,NV,F,UF,NF);

  igl::opengl::glfw::Viewer viewer;
  std::cout<<R"(
  [space]  (turn off animation and) step forward one time step
  A,a  toggle animation 
  L,l  show/hide edges (springs) and verties (point masses)
  R,r  reset to rest configuration
  W,w  toggle horizontal wind
)";

  bool first = true;
  int mesh_id;
  Eigen::MatrixXd U = V; // Current vertices
  const Eigen::MatrixXd Udot0 = Eigen::MatrixXd::Zero(V.rows(),V.cols()); // Initial change. For rigid objects, every row should be equivalent.
  Eigen::MatrixXd Uprev = V - delta_t*Udot0; // Keeping track of previous vertices positions
  

  const auto update = [&]()
  {
    viewer.data_list[mesh_id].set_vertices(U);
    viewer.data_list[mesh_id].compute_normals();
  };

  const auto step = [&]()
  {
    Eigen::MatrixXd fext = Eigen::MatrixXd::Zero(V.rows(),V.cols());
    // gravity
    fext.col(1).setConstant(-9.8);
    const Eigen::MatrixXd U_stash = U;

    vertices_step(U_stash, Uprev, delta_t, fext);

    Uprev = U_stash;
    update();
  };

  viewer.callback_pre_draw = [&](igl::opengl::glfw::Viewer &)->bool
  {
    if(viewer.core().is_animating)
    {
      if(!first)
      {
        step();
      }
      first = false;
    }
    return false;
  };

}
