
//COMP371 - Computer Graphics


#include <iostream>
#include <cmath>
using namespace std;

class Point {
private:
    int x, y, z;

public:
    Point(int x = 0, int y = 0, int z = 0) : x(x), y(y), z(z) {}
    ~Point() {}

    int getX() { return x; }
    int getY() { return y; }
    int getZ() { return z;}

    int translate(int d, char axis) {
        if (axis == 'x') {
            x += d;
            return 0;
        } else if (axis == 'y') {
            y += d;
            return 0;
        }
        if (axis == 'z') {
            z += d;
            return 0;
        }
        return -1;
    }

    void display() {
        cout << "(" << x << ", " << y << ", " << z << ")";
    }
};

class Triangle {
private:
    Point* vertex_1;
    Point* vertex_2;
    Point* vertex_3;

public:
    Triangle(Point* p1 = nullptr, Point* p2 = nullptr, Point* p3 = nullptr) : vertex_1(p1), vertex_2(p2), vertex_3(p3) {}

    ~Triangle() {
        delete vertex_1;
        delete vertex_2;
        delete vertex_3;
    }

    void translate(int d, char axis) {
        if (vertex_1) vertex_1->translate(d, axis);
        if (vertex_2) vertex_2->translate(d, axis);
        if (vertex_3) vertex_3->translate(d, axis);
    }

   double calcArea() {
    if (!vertex_1 || !vertex_2 || !vertex_3) return 0.0;

    int x1 = vertex_1->getX();
    int y1 = vertex_1->getY();
    int z1 = vertex_1->getZ();

    int x2 = vertex_2->getX();
    int y2 = vertex_2->getY();
    int z2 = vertex_2->getZ();

    int x3 = vertex_3->getX();
    int y3 = vertex_3->getY();
    int z3 = vertex_3->getZ();

    double area = 0.5 * abs(x1 * (y2 - y3) + x2 * (y3 - y1) + x3 * (y1 - y2));

    cout << "Calculating area using vertices: ";
    vertex_1->display(); cout << ", ";
    vertex_2->display(); cout << ", ";
    vertex_3->display(); cout << endl;

    cout << "Area = 0.5 * [" << x1 << " * (" << y2 << " - " << y3 << ") + "
                             << x2 << " * (" << y3 << " - " << y1 << ") + "
                             << x3 << " * (" << y1 << " - " << y2 << ") ]\n";
    cout << "Area = " << area << endl;

    return area;
}

    void display() {
        cout << "Vertex 1: ";
        vertex_1->display(); 
        cout << endl;

        cout << "Vertex 2: ";
        vertex_2->display(); 
        cout << endl;

        cout << "Vertex 3: ";
        vertex_3->display(); 
        cout << endl;
    }
};

int main() {
    int choice;
    Triangle* triangle = nullptr;

    do {
        cout << "\nMenu:\n";
        cout << "1. Create Triangle\n";
        cout << "2. Translate Triangle\n";
        cout << "3. Display Triangle\n";
        cout << "4. Calculate Area of Triangle\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        cout << endl;

        switch (choice) {
            case 1: {
                int x1, y1, z1, x2, y2, z2, x3, y3, z3;
                cout << "Enter coordinates of the first point (x y z): ";
                cin >> x1 >> y1 >> z1;
                cout << "Enter coordinates of the second point (x y z): ";
                cin >> x2 >> y2 >> z2;
                cout << "Enter coordinates of the third point (x y z): ";
                cin >> x3 >> y3 >> z3;

                Point* p1 = new Point(x1, y1, z1);
                Point* p2 = new Point(x2, y2, z2);
                Point* p3 = new Point(x3, y3, z3);

                delete triangle; // delete previous triangle if it exists
                triangle = new Triangle(p1, p2, p3);
                break;
            }
            case 2: {
                if (triangle) {
                    int d;
                    char axis;
                    cout << "Enter distance and axis (distance, x/y/z): ";
                    cin >> d >> axis;
                    triangle->translate(d, axis);
                } else {
                    cout << "No triangle created yet.\n";
                }
                break;
            }
            case 3: {
                if (triangle) {
                    triangle->display();
                } else {
                    cout << "No triangle created yet.\n";
                }
                break;
            }
            case 4: {
                if (triangle) {
                    double area = triangle->calcArea();
                    cout << "Area of the triangle: " << area << endl;
                } else {
                    cout << "No triangle created yet.\n";
                }
                break;
            }
            case 5: {
                cout << "Exiting...\n";
                break;
            }
            default:
                cout << "Invalid choice. Try again.\n";
        }
    } while (choice != 5);

    delete triangle;

    return 0;
}