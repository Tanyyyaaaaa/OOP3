#include <gtest/gtest.h>
#include <sstream>
#include "../include/figure.h"
#include "../include/triangle.h"
#include "../include/square.h"
#include "../include/octagon.h"
#include "../include/array.h"

TEST(PointTest, Initialization) {
    Point p{1.5, 2.5};
    EXPECT_DOUBLE_EQ(p.x, 1.5);
    EXPECT_DOUBLE_EQ(p.y, 2.5);
}

TEST(PointTest, Equality) {
    Point p1{1.0, 2.0};
    Point p2{1.0, 2.0};
    Point p3{1.5, 2.5};
    
    EXPECT_TRUE(p1 == p2);
    EXPECT_FALSE(p1 == p3);
}

TEST(TriangleTest, ConstructorAndArea) {
    Point p1{0, 0}, p2{4, 0}, p3{0, 3};
    Triangle triangle(p1, p2, p3);
    
    EXPECT_DOUBLE_EQ(triangle.area(), 6.0);
}

TEST(TriangleTest, GeometricCenter) {
    Point p1{0, 0}, p2{6, 0}, p3{0, 6};
    Triangle triangle(p1, p2, p3);
    Point center = triangle.geometricCenter();
    
    EXPECT_DOUBLE_EQ(center.x, 2.0);
    EXPECT_DOUBLE_EQ(center.y, 2.0);
}

TEST(TriangleTest, CopyConstructor) {
    Point p1{0, 0}, p2{4, 0}, p3{0, 3};
    Triangle triangle1(p1, p2, p3);
    Triangle triangle2(triangle1);
    
    EXPECT_TRUE(triangle1 == triangle2);
}

TEST(TriangleTest, AssignmentOperator) {
    Point p1{0, 0}, p2{4, 0}, p3{0, 3};
    Triangle triangle1(p1, p2, p3);
    Triangle triangle2;
    triangle2 = triangle1;
    
    EXPECT_TRUE(triangle1 == triangle2);
}

TEST(TriangleTest, DoubleConversion) {
    Point p1{0, 0}, p2{4, 0}, p3{0, 3};
    Triangle triangle(p1, p2, p3);
    
    EXPECT_DOUBLE_EQ(static_cast<double>(triangle), 6.0);
}

TEST(SquareTest, ConstructorAndArea) {
    Point p1{0, 0}, p2{2, 0}, p3{2, 2}, p4{0, 2};
    Square square(p1, p2, p3, p4);
    
    EXPECT_DOUBLE_EQ(square.area(), 4.0);
}

TEST(SquareTest, GeometricCenter) {
    Point p1{0, 0}, p2{4, 0}, p3{4, 4}, p4{0, 4};
    Square square(p1, p2, p3, p4);
    Point center = square.geometricCenter();
    
    EXPECT_DOUBLE_EQ(center.x, 2.0);
    EXPECT_DOUBLE_EQ(center.y, 2.0);
}

TEST(SquareTest, CopyConstructor) {
    Point p1{0, 0}, p2{2, 0}, p3{2, 2}, p4{0, 2};
    Square square1(p1, p2, p3, p4);
    Square square2(square1);
    
    EXPECT_TRUE(square1 == square2);
}

TEST(SquareTest, DoubleConversion) {
    Point p1{0, 0}, p2{3, 0}, p3{3, 3}, p4{0, 3};
    Square square(p1, p2, p3, p4);
    
    EXPECT_DOUBLE_EQ(static_cast<double>(square), 9.0);
}

TEST(OctagonTest, ConstructorAndArea) {
    Point p1{1, 0}, p2{0.707, 0.707}, p3{0, 1}, p4{-0.707, 0.707},
          p5{-1, 0}, p6{-0.707, -0.707}, p7{0, -1}, p8{0.707, -0.707};
    Octagon octagon(p1, p2, p3, p4, p5, p6, p7, p8);
    
    EXPECT_GT(octagon.area(), 0.0);
}

TEST(OctagonTest, GeometricCenter) {
    Point p1{0, 0}, p2{2, 0}, p3{3, 1}, p4{3, 2}, p5{2, 3}, p6{0, 3}, p7{-1, 2}, p8{-1, 1};
    Octagon octagon(p1, p2, p3, p4, p5, p6, p7, p8);
    Point center = octagon.geometricCenter();
    
    EXPECT_DOUBLE_EQ(center.x, 1.0);
    EXPECT_DOUBLE_EQ(center.y, 1.5);
}

TEST(OctagonTest, CopyConstructor) {
    Point p1{0, 0}, p2{1, 0}, p3{2, 0}, p4{3, 1}, p5{2, 2}, p6{1, 2}, p7{0, 2}, p8{-1, 1};
    Octagon octagon1(p1, p2, p3, p4, p5, p6, p7, p8);
    Octagon octagon2(octagon1);
    
    EXPECT_TRUE(octagon1 == octagon2);
}

TEST(OctagonTest, DoubleConversion) {
    Point p1{0, 0}, p2{1, 0}, p3{2, 0}, p4{3, 1}, p5{2, 2}, p6{1, 2}, p7{0, 2}, p8{-1, 1};
    Octagon octagon(p1, p2, p3, p4, p5, p6, p7, p8);
    
    double area = static_cast<double>(octagon);
    EXPECT_GT(area, 0.0);
}

TEST(FigureArrayTest, DefaultConstructor) {
    FigureArray array;
    EXPECT_EQ(array.size(), 0);
    EXPECT_TRUE(array.is_empty());
    EXPECT_DOUBLE_EQ(array.totalArea(), 0.0);
}

TEST(FigureArrayTest, AddAndSize) {
    FigureArray array;
    Point p1{0, 0}, p2{4, 0}, p3{0, 3};
    
    Triangle* triangle = new Triangle(p1, p2, p3);
    array.add(triangle);
    
    EXPECT_EQ(array.size(), 1);
    EXPECT_FALSE(array.is_empty());
}

TEST(FigureArrayTest, TotalArea) {
    FigureArray array;
    Point p1{0, 0}, p2{4, 0}, p3{0, 3};
    Point p4{0, 0}, p5{2, 0}, p6{2, 2}, p7{0, 2};
    
    Triangle* triangle = new Triangle(p1, p2, p3);
    Square* square = new Square(p4, p5, p6, p7);
    
    array.add(triangle);
    array.add(square);
    
    EXPECT_DOUBLE_EQ(array.totalArea(), 6.0 + 4.0);
}

TEST(FigureArrayTest, RemoveFigure) {
    FigureArray array;
    Point p1{0, 0}, p2{4, 0}, p3{0, 3};
    
    Triangle* triangle = new Triangle(p1, p2, p3);
    array.add(triangle);
    
    EXPECT_EQ(array.size(), 1);
    array.remove(0);
    EXPECT_EQ(array.size(), 0);
    EXPECT_TRUE(array.is_empty());
}

TEST(FigureArrayTest, Clear) {
    FigureArray array;
    Point p1{0, 0}, p2{4, 0}, p3{0, 3};
    
    Triangle* triangle = new Triangle(p1, p2, p3);
    array.add(triangle);
    
    EXPECT_EQ(array.size(), 1);
    array.clear();
    EXPECT_EQ(array.size(), 0);
    EXPECT_TRUE(array.is_empty());
    EXPECT_DOUBLE_EQ(array.totalArea(), 0.0);
}

TEST(FigureArrayTest, CopyConstructor) {
    FigureArray array1;
    Point p1{0, 0}, p2{4, 0}, p3{0, 3};
    
    Triangle* triangle = new Triangle(p1, p2, p3);
    array1.add(triangle);
    
    FigureArray array2(array1);
    EXPECT_EQ(array1.size(), array2.size());
    EXPECT_DOUBLE_EQ(array1.totalArea(), array2.totalArea());
}

TEST(FigureArrayTest, AssignmentOperator) {
    FigureArray array1;
    Point p1{0, 0}, p2{4, 0}, p3{0, 3};
    
    Triangle* triangle = new Triangle(p1, p2, p3);
    array1.add(triangle);
    
    FigureArray array2;
    array2 = array1;
    
    EXPECT_EQ(array1.size(), array2.size());
    EXPECT_DOUBLE_EQ(array1.totalArea(), array2.totalArea());
}

TEST(FigureArrayTest, MoveConstructor) {
    FigureArray array1;
    Point p1{0, 0}, p2{4, 0}, p3{0, 3};
    
    Triangle* triangle = new Triangle(p1, p2, p3);
    array1.add(triangle);
    
    size_t originalSize = array1.size();
    double originalArea = array1.totalArea();
    
    FigureArray array2(std::move(array1));
    
    EXPECT_EQ(array2.size(), originalSize);
    EXPECT_DOUBLE_EQ(array2.totalArea(), originalArea);
    EXPECT_EQ(array1.size(), 0);
}

TEST(FigureArrayTest, OutOfRangeAccess) {
    FigureArray array;
    EXPECT_THROW(array[0], std::out_of_range);
}

TEST(FigureArrayTest, OutOfRangeRemove) {
    FigureArray array;
    EXPECT_THROW(array.remove(0), std::out_of_range);
}

TEST(IOStreamTest, TriangleInputOutput) {
    Triangle triangle;
    std::istringstream input("0 0 4 0 0 3");
    input >> triangle;
    
    std::ostringstream output;
    output << triangle;
    
    EXPECT_FALSE(output.str().empty());
}

TEST(IOStreamTest, SquareInputOutput) {
    Square square;
    std::istringstream input("0 0 2 0 2 2 0 2");
    input >> square;
    
    std::ostringstream output;
    output << square;
    
    EXPECT_FALSE(output.str().empty());
}

TEST(IOStreamTest, OctagonInputOutput) {
    Octagon octagon;
    std::istringstream input("0 0 1 0 2 1 2 2 1 3 0 3 -1 2 -1 1");
    input >> octagon;
    
    std::ostringstream output;
    output << octagon;
    
    EXPECT_FALSE(output.str().empty());
}

TEST(PolymorphismTest, FigurePointer) {
    Point p1{0, 0}, p2{4, 0}, p3{0, 3};
    Triangle triangle(p1, p2, p3);
    
    Figure* figurePtr = &triangle;
    
    EXPECT_DOUBLE_EQ(figurePtr->area(), 6.0);
    EXPECT_DOUBLE_EQ(static_cast<double>(*figurePtr), 6.0);
}

TEST(PolymorphismTest, CloneMethod) {
    Point p1{0, 0}, p2{2, 0}, p3{2, 2}, p4{0, 2};
    Square square(p1, p2, p3, p4);
    
    auto cloned = square.clone();
    EXPECT_DOUBLE_EQ(cloned->area(), 4.0);
}

int main(int argc, char **argv) {
    ::testing::InitGoogleTest(&argc, argv);
    return RUN_ALL_TESTS();
}