struct Point {
    double x, y;
    Point(double x = 0, double y = 0) : x(x), y(y) {}

    Point operator+(const Point &b) const { return {x + b.x, y + b.y}; }
    Point operator-(const Point &b) const { return {x - b.x, y - b.y}; }
    Point operator*(double s) const { return {x * s, y * s}; }
    Point operator/(double s) const { return {x / s, y / s}; }

    double operator*(const Point &b) const { return x * b.x + y * b.y; } // 內積
    double operator^(const Point &b) const { return x * b.y - y * b.x; } // 外積

    bool operator<(const Point &b) const {
        return sgn(x - b.x) ? x < b.x : y < b.y;
    }
    bool operator>(const Point &b) const {
        return b < *this;
    }
    bool operator==(const Point &b) const {
        return sgn(x - b.x) == 0 && sgn(y - b.y) == 0;
    }
    bool operator!=(const Point &b) const {
        return !(*this == b);
    }
    double dist2() const { return x * x + y * y; }
    double len() const { return hypot(x, y); }
    Point unit() const { return *this / len(); }
    Point rot90() const { return {-y, x}; } // 逆時針旋轉 90 度
    Point rot(double rad) const { // 逆時針旋轉 rad 弧度
        return {x * cos(rad) - y * sin(rad), x * sin(rad) + y * cos(rad)};
    }
};
