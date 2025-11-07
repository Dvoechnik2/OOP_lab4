#include "square.h"
#include "rectangle.h"
#include "trapezoid.h"
#include "figure_array.h"
#include "gtest/gtest.h"
#include <cmath>
#include <memory>

using PointD = Point<double>;
using SquareD = Square<double>;
using RectD = Rectangle<double>;
using TrapD = Trapezoid<double>;

TEST(SquareTest, AreaAndCenter) {
    SquareD s(PointD{0,0}, PointD{2,0}, PointD{2,2}, PointD{0,2});
    EXPECT_NEAR(s.area(), 4.0, 1e-9);
    PointD center = s.geometricCenter();
    EXPECT_NEAR(center.x, 1.0, 1e-9);
    EXPECT_NEAR(center.y, 1.0, 1e-9);
}

TEST(SquareTest, Equality) {
    SquareD s1(PointD{0,0}, PointD{1,0}, PointD{1,1}, PointD{0,1});
    SquareD s2(PointD{0,0}, PointD{1,0}, PointD{1,1}, PointD{0,1});
    EXPECT_TRUE(s1 == s2);
}

TEST(RectangleTest, AreaAndCenter) {
    RectD r(PointD{0,0}, PointD{3,0}, PointD{3,2}, PointD{0,2});
    EXPECT_NEAR(r.area(), 6.0, 1e-9);
    PointD center = r.geometricCenter();
    EXPECT_NEAR(center.x, 1.5, 1e-9);
    EXPECT_NEAR(center.y, 1.0, 1e-9);
}

TEST(TrapezoidTest, AreaAndCenter) {
    TrapD t(PointD{0,0}, PointD{4,0}, PointD{3,2}, PointD{1,2});
    EXPECT_NEAR(t.area(), 6.0, 1e-9);
    PointD center = t.geometricCenter();
    EXPECT_NEAR(center.x, 2.0, 1e-9);
    EXPECT_NEAR(center.y, 8.0 / 9.0, 1e-6);
}

TEST(FigureTest, DoubleConversion) {
    SquareD s(PointD{0,0}, PointD{2,0}, PointD{2,2}, PointD{0,2});
    double area = static_cast<double>(s);
    EXPECT_NEAR(area, 4.0, 1e-9);
}

TEST(ArrayTest, AddAndSize) {
    Array<int> arr;
    arr.add(10);
    arr.add(20);
    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[0], 10);
    EXPECT_EQ(arr[1], 20);
}

TEST(ArrayTest, Remove) {
    Array<std::string> arr;
    arr.add("hello");
    arr.add("world");
    arr.add("test");
    arr.remove(1);
    EXPECT_EQ(arr.size(), 2);
    EXPECT_EQ(arr[0], "hello");
    EXPECT_EQ(arr[1], "test");
}

TEST(ArrayTest, Resize) {
    Array<int> arr;
    arr.add(1);
    arr.add(2);
    arr.add(3);
    arr.add(4);
    arr.add(5);
    EXPECT_EQ(arr.size(), 5);
    EXPECT_EQ(arr[4], 5);
}

TEST(ArrayTest, PolymorphismWithSharedPtr) {
    Array<std::shared_ptr<Figure<double>>> figArr;
    figArr.add(std::make_shared<SquareD>(PointD{0,0}, PointD{1,0}, PointD{1,1}, PointD{0,1}));
    figArr.add(std::make_shared<RectD>(PointD{0,0}, PointD{2,0}, PointD{2,1}, PointD{0,1}));

    EXPECT_EQ(figArr.size(), 2);
    EXPECT_NEAR(figArr[0]->area(), 1.0, 1e-9);
    EXPECT_NEAR(figArr[1]->area(), 2.0, 1e-9);

    double totalArea = static_cast<double>(*figArr[0]) + static_cast<double>(*figArr[1]);
    EXPECT_NEAR(totalArea, 3.0, 1e-9);
}