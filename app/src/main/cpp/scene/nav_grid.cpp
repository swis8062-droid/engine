#include "nav_grid.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
namespace dce {
NavGrid::NavGrid(int w,int h,float s):width_(w),height_(h),cellSize_(s),blocked_(w>0&&h>0?static_cast<std::size_t>(w)*h:0,0){}
bool NavGrid::valid()const{return width_>0&&height_>0&&cellSize_>0&&blocked_.size()==static_cast<std::size_t>(width_)*height_;}
int NavGrid::index(GridPoint p)const{return p.y*width_+p.x;}
bool NavGrid::walkable(GridPoint p)const{return valid()&&p.x>=0&&p.y>=0&&p.x<width_&&p.y<height_&&!blocked_[index(p)];}
bool NavGrid::setBlocked(GridPoint p,bool b){if(!valid()||p.x<0||p.y<0||p.x>=width_||p.y>=height_)return false;blocked_[index(p)]=b?1:0;return true;}
std::vector<GridPoint> NavGrid::findPath(GridPoint start,GridPoint goal)const{
 if(!walkable(start)||!walkable(goal))return {};
 const int total=width_*height_;std::vector<float> g(total,std::numeric_limits<float>::infinity());std::vector<int> parent(total,-1);std::vector<std::uint8_t> closed(total,0);
 auto heuristic=[&](GridPoint p){return float(std::abs(p.x-goal.x)+std::abs(p.y-goal.y));};
 struct Entry{int idx;float f;};std::vector<Entry> open;int si=index(start),gi=index(goal);g[si]=0;open.push_back({si,heuristic(start)});
 const GridPoint dirs[4]={{1,0},{-1,0},{0,1},{0,-1}};
 while(!open.empty()){auto it=std::min_element(open.begin(),open.end(),[](auto a,auto b){return a.f<b.f;});int cur=it->idx;open.erase(it);if(closed[cur])continue;closed[cur]=1;if(cur==gi)break;GridPoint p{cur%width_,cur/width_};
 for(auto d:dirs){GridPoint n{p.x+d.x,p.y+d.y};if(!walkable(n))continue;int ni=index(n);if(closed[ni])continue;float ng=g[cur]+1;if(ng<g[ni]){g[ni]=ng;parent[ni]=cur;open.push_back({ni,ng+heuristic(n)});}}
 }
 if(!closed[gi]) return {};
 std::vector<GridPoint> path;
 for(int at=gi;at!=-1;at=parent[at]) path.push_back({at%width_,at/width_});
 std::reverse(path.begin(),path.end());
 return path;
}
}