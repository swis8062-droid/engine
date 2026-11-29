#pragma once
#include <cstdint>
#include <vector>
namespace dce {
struct GridPoint { int x{0},y{0}; bool operator==(const GridPoint& r)const{return x==r.x&&y==r.y;} };
class NavGrid {
public:
 NavGrid(int width,int height,float cellSize=1.0f);
 bool valid()const; int width()const{return width_;} int height()const{return height_;} float cellSize()const{return cellSize_;}
 bool walkable(GridPoint)const; bool setBlocked(GridPoint,bool blocked=true);
 std::vector<GridPoint> findPath(GridPoint start,GridPoint goal)const;
private: int width_,height_;float cellSize_;std::vector<std::uint8_t> blocked_;int index(GridPoint)const;
};
}