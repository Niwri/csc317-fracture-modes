#include "catmull_clark.h"
#include <unordered_map>
#include <utility>
#include <functional>
#include <Eigen/Geometry>

#include <iostream>

struct pair_hash {
    template <class T1, class T2>
    std::size_t operator () (const std::pair<T1,T2> &p) const {
        auto h1 = std::hash<T1>{}(p.first);
        auto h2 = std::hash<T2>{}(p.second);

        return h1 ^ (h2 << 1);  // Shift h2 to break symmetry
    }
};


Eigen::RowVector3d quad_normal_temp(
  const Eigen::RowVector3d & a, 
  const Eigen::RowVector3d & b, 
  const Eigen::RowVector3d & c,
  const Eigen::RowVector3d & d)
{
  return (c-a).cross(d-b).normalized();
}


void catmull_clark(
  const Eigen::MatrixXd & V,
  const Eigen::MatrixXi & F,
  const int num_iters,
  Eigen::MatrixXd & SV,
  Eigen::MatrixXi & SF)
{
  ////////////////////////////////////////////////////////////////////////////
  // Replace with your code here:
  SV = V;
  SF = F;
  int currItr = num_iters;
  while(currItr-- > 0) {
    Eigen::MatrixXd newV;
    Eigen::MatrixXi newF;
    
    std::unordered_map<std::pair<int, int>, std::vector<int>, pair_hash> edgeFaceMap; // Each edge should have at most 2 faces 
    
    Eigen::MatrixXd normalFace = Eigen::MatrixXd::Zero(SF.rows(), 3);
    // std::cout << "A" << std::endl;
    // Count edges. Euler's formula do not work for objects like the torus
    for(int i = 0; i < SF.rows(); i++) {
      for(int j = 0; j < SF.cols(); j++) {
        int minIndex = std::min(SF(i, j), SF(i, (j+1)%SF.cols()));
        int maxIndex = std::max(SF(i, j), SF(i, (j+1)%SF.cols()));
        if(edgeFaceMap.find({minIndex, maxIndex}) == edgeFaceMap.end())
          edgeFaceMap.insert({{minIndex, maxIndex}, std::vector<int>{i}});
        else
          edgeFaceMap[{minIndex, maxIndex}].push_back(i);
      }

    }

    int edgeVertices = edgeFaceMap.size();
    int faceVertices = SF.rows();
    int originalVertices = SV.rows();
    newV = Eigen::MatrixXd::Zero(edgeVertices + faceVertices + originalVertices, 3);

    Eigen::MatrixXd averageFace = Eigen::MatrixXd::Zero(SV.rows(), 3);
    Eigen::MatrixXd averageEdge = Eigen::MatrixXd::Zero(SV.rows(), 3);
    std::vector<int> faceNum = std::vector<int>(SV.rows(), 0);
    std::vector<int> edgeNum = std::vector<int>(SV.rows(), 0);

    // std::cout << "A" << std::endl;

    // Get average of face points
    for(int i = 0; i < SF.rows(); i++) {
      newV.row(i) = Eigen::RowVector3d::Zero();

      for(int j = 0; j < SF.cols(); j++) {
        newV.row(i) += SV.row(SF(i, j));
        faceNum[SF(i, j)] += 1;
      }
      newV.row(i) /= SF.cols();
      
      // Sum face points for vertices (to get new position)
      for(int j = 0; j < SF.cols(); j++)
        averageFace.row(SF(i, j)) += newV.row(i);
      
      // Get normal of face 
      normalFace.row(i) = quad_normal_temp(SV.row(SF(i, 0)), SV.row(SF(i, 1)), SV.row(SF(i, 2)), SV.row(SF(i, 3))).normalized();
    }


    // std::cout << "A" << std::endl;
    // Initialize edge vertices and record mapping with face and original vertices 
    std::unordered_map<std::pair<int, int>, std::vector<int>, pair_hash> vertexFaceMap; 
    int currIndex = SF.rows() + SV.rows();
    for(auto it = edgeFaceMap.begin(); it != edgeFaceMap.end(); it++) {
      int vertexIndexA = (it->first).first;
      int vertexIndexB = (it->first).second;
      
      // Calculate edge point
      Eigen::RowVector3d edge = SV.row(vertexIndexA) + SV.row(vertexIndexB);
      for(int i = 0; i < it->second.size(); i++)
        edge += newV.row(it->second[i]);
      edge /= (2 + it->second.size());
      newV.row(currIndex) = edge;

      // Sum edge midpoints to connected vertices
      averageEdge.row(vertexIndexA) += edge;
      edgeNum[vertexIndexA] += 1;
      averageEdge.row(vertexIndexB) += edge;
      edgeNum[vertexIndexB] += 1;
      
      // Map edge point with connected face points  and vertices
      vertexIndexA += SF.rows();
      vertexIndexB += SF.rows();
      for(int i = 0; i < it->second.size(); i++) {
        if(vertexFaceMap.find({it->second[i], vertexIndexA}) == vertexFaceMap.end())
          vertexFaceMap.insert({{it->second[i], vertexIndexA}, std::vector<int>{currIndex}});
        else
          vertexFaceMap[{it->second[i], vertexIndexA}].push_back(currIndex);
          
        if(vertexFaceMap.find({it->second[i], vertexIndexB}) == vertexFaceMap.end())
          vertexFaceMap.insert({{it->second[i], vertexIndexB}, std::vector<int>{currIndex}});
        else {
          vertexFaceMap[{it->second[i], vertexIndexB}].push_back(currIndex);
          // std::cout << it->second[i] << ", " << vertexIndexB << std::endl;
        }
      }
      currIndex++;
    }

    // Update original vertices
    for(int i = 0; i < SV.rows(); i++)
      newV.row(i + SF.rows()) = (SV.row(i) * (faceNum[i] - 3) + 2 * averageEdge.row(i) / edgeNum[i] + averageFace.row(i) / faceNum[i]) / faceNum[i];

    // std::cout << currIndex - faceVertices - originalVertices << " " << faceVertices << " " << originalVertices << " " << edgeVertices << " " << std::endl;
    // std::cout << "A" << std::endl;



    newF = Eigen::MatrixXi::Zero(vertexFaceMap.size(), 4);  // Resize to actual number of faces
    int faceIndex = 0;
    // Using vertex face mapping, create faces
    for(auto it = vertexFaceMap.begin(); it != vertexFaceMap.end(); it++) {
      int cornerA = it->first.first;
      int cornerC = it->first.second;
      if(it->second.size() >= 2) { 
        int cornerB = it->second[0];
        int cornerD = it->second[1];
        
        // TODO: Check for normal direction being the same direction as original normal via dot-product. If not the same, flip order
        if(quad_normal_temp(newV.row(cornerA), newV.row(cornerB), newV.row(cornerC), newV.row(cornerD)).normalized().dot(normalFace.row(cornerA)) > 0)
          newF.row(faceIndex++) = Eigen::RowVector4i(cornerA, cornerB, cornerC, cornerD);
        else
          newF.row(faceIndex++) = Eigen::RowVector4i(cornerC, cornerB, cornerA, cornerD);
      } else {
        std::cout << "ERROR: Not enough corners in vector: " << it->second.size() << std::endl;
      }
    }

    SV = newV;
    SF = newF;

    // std::cout << "Done " << currItr << " / " << num_iters <<  std::endl;
    // std::cout << "WTF " << currItr << " / " << num_iters <<  std::endl;
  }
  // std::cout << "Doneeee" << std::endl;
  ////////////////////////////////////////////////////////////////////////////
}
