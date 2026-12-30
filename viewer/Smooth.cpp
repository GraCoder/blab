// SPDX-License-Identifier: GPL-2.0-or-later
#include "Native.h"
#include <Eigen/Sparse>
using namespace lab;

MeshResult smoothCompare(const Params &v) {
  NativeMesh base=gridCube(8,0),out;
  for(auto &p:base.vertices) {
    bool peak=p==P(0,0,1);
    p.z()=(p.z()-1)*.19f+(peak?v[0]:0);
  }
  float initial=base.finish().volume;
  int n=int(base.vertices.size());
  std::vector<Face> adjacent(n);
  for(auto &f:base.faces) {
    int prev=f.back();
    for(int i:f) {adjacent[prev].push_back(i);prev=i;}
  }
  for(int method:{0,1}) {
    NativeMesh part=base;
    if(!method) {
      // MOD_smooth.cc 的邻边中点平均，每一轮使用同一份旧坐标。
      for(int pass=0;pass<int(v[1]);pass++) {
        auto old=part.vertices;
        for(int i=0;i<n;i++) {
          P sum;
          for(int j:adjacent[i]) sum+=(old[i]+old[j])*.5f;
          part.vertices[i]+=(sum/float(adjacent[i].size())-old[i])*v[2];
        }
      }
    } else {
      // 闭合四边形网格使用均匀权重隐式拉普拉斯平滑，三维共用一次分解。
      Eigen::SparseMatrix<double> matrix(n,n);
      Eigen::MatrixXd xyz(n,3);
      for(int i=0;i<n;i++) {
        matrix.insert(i,i)=1+double(v[2])*adjacent[i].size();
        for(int j:adjacent[i])matrix.insert(i,j)=-v[2];
        for(int j=0;j<3;j++)xyz(i,j)=part.vertices[i][j];
      }
      Eigen::SimplicialLDLT<Eigen::SparseMatrix<double>> solver(matrix);
      checkMesh(solver.info()==Eigen::Success,"Laplacian factorization");
      for(int pass=0;pass<int(v[1]);pass++) xyz=solver.solve(xyz).eval();
      P center;
      for(int i=0;i<n;i++) {
        for(int j=0;j<3;j++)part.vertices[i][j]=float(xyz(i,j));
        center+=part.vertices[i];
      }
      if(v[3]) {
        center/=float(n);
        float scale=std::cbrt(initial/part.finish().volume);
        for(auto &p:part.vertices) p=center+(p-center)*scale;
        checkMesh(std::abs(part.finish().volume-initial)<1e-4f,"Volume preservation");
      }
    }
    // 分开两组模型，避免结果放大后跨越显示分界线。
    float extent=0;
    for(P p:part.vertices) extent=std::max(extent,std::abs(p.x()));
    for(P p:part.vertices) out.add(p*.72f+P((method?1:-1)*(.72f*extent+.12f),0,0));
    for(auto f:part.faces) {for(int &i:f)i+=method*n;out.faces.push_back(f);}
  }
  return out.finish();
}
