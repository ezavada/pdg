// Exact-outline family preparation. Each union knot inserts a collinear point.
namespace {
struct MorphContour {
    std::vector<Point> points;
    std::vector<unsigned> landmarks;
};
double morphArea(const std::vector<Point>& points){double area=0;for(size_t i=0;i<points.size();++i){const auto a=points[i],b=points[(i+1)%points.size()];area+=double(a.x)*b.y-double(a.y)*b.x;}return area;}
struct MorphSegment {
    std::vector<Point> points;
    std::vector<double> knots;
    explicit MorphSegment(std::vector<Point> values):points(std::move(values)) {
        knots.push_back(0);
        for(size_t i=1;i<points.size();++i)knots.push_back(knots.back()+std::hypot(double(points[i].x)-points[i-1].x,double(points[i].y)-points[i-1].y));
        const double length=knots.back();
        for(size_t i=0;i<knots.size();++i)knots[i]=length?knots[i]/length:double(i)/(knots.size()-1);
    }
    Point at(double t) const {
        const auto upper=std::lower_bound(knots.begin(),knots.end(),t);
        if(upper==knots.end())return points.back();
        const size_t i=upper-knots.begin();
        if(*upper==t || i==0)return points[i];
        const double fraction=(t-knots[i-1])/(knots[i]-knots[i-1]);
        return Point(points[i-1].x+(points[i].x-double(points[i-1].x))*fraction,
            points[i-1].y+(points[i].y-double(points[i-1].y))*fraction);
    }
};
}
std::vector<Polygon> prepareMorph(const std::vector<const Polygon*>& polygons,const MorphPreparationOptions& options) {
    if(polygons.empty() || polygons.size()>10000)throw std::invalid_argument("prepareMorph requires a nonempty polygon family of at most 10000 forms");
    if(options.maxPoints<3 || options.maxPoints>1000000)throw std::invalid_argument("maxPoints must be between 3 and 1000000");
    const bool landmarks=!options.landmarks.empty();
    if(landmarks && options.landmarks.size()!=polygons.size())throw std::invalid_argument("Provide one landmark array for every polygon");
    const size_t segments=landmarks?options.landmarks[0].size():1;
    if(!segments || segments>options.maxPoints)throw std::invalid_argument("Landmark arrays must be nonempty and within maxPoints");
    std::vector<MorphContour> contours;
    for(size_t form=0;form<polygons.size();++form) {
        if(!polygons[form])throw std::invalid_argument("prepareMorph requires Polygon inputs");
        MorphContour contour;contour.points=morphPoints(*polygons[form]);
        const auto n=contour.points.size();
        if(n>options.maxPoints)throw std::invalid_argument("Original outline exceeds maxPoints");
        if(landmarks){
            contour.landmarks=options.landmarks[form];
            if(contour.landmarks.size()!=segments)throw std::invalid_argument("Landmark arrays must have equal lengths");
            std::set<unsigned> unique;
            for(auto index:contour.landmarks)if(index>=n || !unique.insert(index).second)throw std::invalid_argument("Landmarks must be distinct valid vertex indices");
            if(segments>1){size_t forward=0,backward=0;
                for(size_t i=0;i<segments;++i){const auto a=contour.landmarks[i],b=contour.landmarks[(i+1)%segments];forward+=(b+n-a)%n;backward+=(a+n-b)%n;}
                if(forward!=n && backward!=n)throw std::invalid_argument("Landmarks must follow a cyclic traversal");
                if(forward!=n){std::reverse(contour.points.begin(),contour.points.end());for(auto& index:contour.landmarks)index=n-1-index;}
            }
        }
        if(!landmarks && morphArea(contour.points)<0)std::reverse(contour.points.begin(),contour.points.end());
        if(!landmarks){
            size_t first=0;
            Point center;double radius=0;
            for(const auto& p:contour.points){center.x+=p.x/n;center.y+=p.y/n;}
            for(const auto& p:contour.points)radius+=std::hypot(double(p.x)-center.x,double(p.y)-center.y)/n;
            if(contours.empty()){
                for(size_t i=1;i<n;++i)if(contour.points[i].x<contour.points[first].x || (contour.points[i].x==contour.points[first].x && contour.points[i].y<contour.points[first].y))first=i;
            }else{
                const auto& reference=contours.front().points;Point rc;double rr=0;
                for(const auto& p:reference){rc.x+=p.x/reference.size();rc.y+=p.y/reference.size();}
                for(const auto& p:reference)rr+=std::hypot(double(p.x)-rc.x,double(p.y)-rc.y)/reference.size();
                auto ref=reference;ref.push_back(ref.front());MorphSegment referencePath(std::move(ref));
                double best=std::numeric_limits<double>::infinity();
                for(size_t candidate=0;candidate<n;++candidate){
                    std::vector<Point> path;path.reserve(n+1);for(size_t j=0;j<=n;++j)path.push_back(contour.points[(candidate+j)%n]);MorphSegment candidatePath(std::move(path));
                    double cost=0;
                    for(unsigned sample=0;sample<32;++sample){const auto a=referencePath.at(sample/32.),b=candidatePath.at(sample/32.);
                        const double x=(a.x-rc.x)/(rr?rr:1)-(b.x-center.x)/(radius?radius:1),y=(a.y-rc.y)/(rr?rr:1)-(b.y-center.y)/(radius?radius:1);cost+=x*x+y*y;}
                    if(cost<best){best=cost;first=candidate;}
                }
            }
            std::rotate(contour.points.begin(),contour.points.begin()+first,contour.points.end());
            contour.landmarks={0};
        }
        contours.push_back(std::move(contour));
    }
    std::vector<std::vector<Point>> prepared(contours.size());
    for(size_t segment=0;segment<segments;++segment) {
        std::vector<MorphSegment> paths;std::vector<double> knots{0};
        for(const auto& contour:contours){
            const size_t n=contour.points.size(),start=contour.landmarks[segment],end=contour.landmarks[(segment+1)%segments];
            std::vector<Point> points{contour.points[start]};
            for(size_t index=(start+1)%n;index!=end;index=(index+1)%n)points.push_back(contour.points[index]);
            points.push_back(contour.points[end]);paths.emplace_back(std::move(points));
            for(double t:paths.back().knots)if(t<1)knots.push_back(t);
        }
        std::sort(knots.begin(),knots.end());knots.erase(std::unique(knots.begin(),knots.end()),knots.end());
        if(prepared[0].size()+knots.size()>options.maxPoints)throw std::invalid_argument("Common outline correspondence exceeds maxPoints");
        for(size_t form=0;form<paths.size();++form)for(double t:knots)prepared[form].push_back(paths[form].at(t));
    }
    std::vector<Polygon> result;result.reserve(prepared.size());
    for(auto& points:prepared){if(points.size()<3)throw std::invalid_argument("Preparation produced fewer than three points");result.emplace_back(points);}
    return result;
}
