#include <Eigen/Sparse>
#include <Eigen/Dense>
#include <raylib.h>
#include <iostream>

using namespace std;
using namespace Eigen;

typedef int(*rule_simple)(int neighbors, int current_state);

class Automaton {
    private:
        int rows;
        int cols;
        Eigen::ArrayXXi grid;
        Eigen::ArrayXXi grid_temp;

    public:
        Automaton(int r, int c);
        ~Automaton();
        void step(rule_simple rule);
        void draw(Rectangle rect);
};