#ifndef PDG_HEXGRID_H_INCLUDED
#define PDG_HEXGRID_H_INCLUDED
#include "pdg/sys/coordinates.h"
#include <array>
#include <algorithm>
#include <compare>
#include <cstdlib>
#include <vector>
#include <cmath>
#include <cstdint>
#include <limits>
#include <stdexcept>
namespace pdg {
struct HexCoord {
    int32_t q=0,r=0;
    auto operator<=>(const HexCoord&) const = default;
    static int32_t checked(int64_t v) {
        if(v<INT32_MIN || v>INT32_MAX)throw std::out_of_range("Hex coordinate overflow");
        return static_cast<int32_t>(v);
    }
    HexCoord neighbor(unsigned direction) const {
        static constexpr int d[6][2]={{1,0},{0,1},{-1,1},{-1,0},{0,-1},{1,-1}};
        if(direction>=6)throw std::out_of_range("Hex direction must be 0..5");
        return {checked(int64_t(q)+d[direction][0]),checked(int64_t(r)+d[direction][1])};
    }
    int64_t distance(HexCoord other) const {
        auto dq=int64_t(q)-other.q,dr=int64_t(r)-other.r;
        return (std::abs(dq)+std::abs(dr)+std::abs(dq+dr))/2;
    }
    // Offset coordinate conversions use floor division, including negative odd rows.
    static int32_t half(int32_t v,bool even) { return checked((int64_t(v)+(even?(v&1):-(v&1)))/2); }
    static HexCoord fromOffset(int32_t col,int32_t row,bool columns=false,bool even=false) {
        return columns?HexCoord{col,checked(int64_t(row)-half(col,even))}:HexCoord{checked(int64_t(col)-half(row,even)),row};
    }
    HexCoord toOffset(bool columns=false,bool even=false) const {
        return columns?HexCoord{q,checked(int64_t(r)+half(q,even))}:HexCoord{checked(int64_t(q)+half(r,even)),r};
    }
    static HexCoord round(double q,double r) {
        if(!std::isfinite(q)||!std::isfinite(r)||std::abs(q)>INT32_MAX+1.0||std::abs(r)>INT32_MAX+1.0)throw std::out_of_range("Nonfinite or excessive hex coordinate");
        double s=-q-r,iq=std::floor(q+.5),ir=std::floor(r+.5),is=std::floor(s+.5);
        double dq=std::abs(iq-q),dr=std::abs(ir-r),ds=std::abs(is-s);
        // Ties prefer correcting q, then r, then s.
        if(dq>=dr && dq>=ds)iq=-ir-is;else if(dr>=ds)ir=-iq-is;
        return {checked(int64_t(iq)),checked(int64_t(ir))};
    }
    std::vector<HexCoord> range(unsigned radius,bool ring=false) const {
        if(radius>512)throw std::out_of_range("Hex range allocation exceeds limit");
        std::vector<HexCoord> out;
        for(int x=-int(radius);x<=int(radius);++x) {
            for(int y=std::max(-int(radius),-x-int(radius));y<=std::min(int(radius),-x+int(radius));++y) {
                HexCoord c{checked(int64_t(q)+x),checked(int64_t(r)+y)};
                if(!ring||distance(c)==radius)out.push_back(c);
            }
        }
        return out;
    }
    std::vector<HexCoord> line(HexCoord end) const {
        auto n=distance(end);if(n>1000000)throw std::out_of_range("Hex line allocation exceeds limit");
        std::vector<HexCoord> out;out.reserve(n+1);
        for(int64_t i=0;i<=n;++i){double t=n?double(i)/n:0;out.push_back(round(q+(double(end.q)-q)*t,r+(double(end.r)-r)*t));}return out;
    }
};
struct HexLayout {
    bool pointy=true;
    double radius=16;
    Point origin;
    HexLayout(bool pointy=true,double radius=16,Point origin=Point()):pointy(pointy),radius(radius),origin(origin) {
        if(!std::isfinite(radius)||PDG_BASE_COORD_TYPE(radius)<=0||radius>std::numeric_limits<PDG_BASE_COORD_TYPE>::max()/4.||!std::isfinite(origin.x)||!std::isfinite(origin.y))throw std::invalid_argument("Invalid hex layout");
    }
    Point center(HexCoord c) const {
        return pointy?Point(origin.x+std::sqrt(3.)*radius*(double(c.q)+double(c.r)/2),origin.y+1.5*radius*c.r):Point(origin.x+1.5*radius*c.q,origin.y+std::sqrt(3.)*radius*(double(c.r)+double(c.q)/2));
    }
    std::array<double,2> fractional(Point p) const {double x=(double(p.x)-origin.x)/radius,y=(double(p.y)-origin.y)/radius;return pointy?std::array<double,2>{x/std::sqrt(3.)-y/3,2*y/3}:std::array<double,2>{2*x/3,y/std::sqrt(3.)-x/3};}
    HexCoord pick(Point p) const {auto f=fractional(p);return HexCoord::round(f[0],f[1]);}
    // Clockwise corners: edge i faces neighbor i in both orientations.
    std::array<Point,6> corners(HexCoord c) const {
        auto p=center(c);std::array<Point,6> result;
        constexpr double h=.86602540378443864676;
        static constexpr double pointyCorners[6][2]={{h,-.5},{h,.5},{0,1},{-h,.5},{-h,-.5},{0,-1}};
        static constexpr double flatCorners[6][2]={{1,0},{.5,h},{-.5,h},{-1,0},{-.5,-h},{.5,-h}};
        const auto& normals=pointy?pointyCorners:flatCorners;
        for(unsigned i=0;i<6;++i)result[i]=Point(p.x+radius*normals[i][0],p.y+radius*normals[i][1]);return result;
    }
};
}
#endif
