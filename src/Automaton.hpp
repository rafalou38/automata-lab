#include <Eigen/Sparse>
// #include <Eigen/Dense>
#include <raylib.h>
#include <iostream>
#include <stdio.h>

using namespace std;
using namespace Eigen;

typedef int(*rule_simple)(int neighbors, int current_state);

class Automaton {
    private:
    public:
        Eigen::ArrayXXi grid;
        Eigen::ArrayXXi grid_temp;
        
        int rows;
        int cols;
        Automaton(int r, int c);
        ~Automaton();
        void step(rule_simple rule);
        void draw(Rectangle rect);
};