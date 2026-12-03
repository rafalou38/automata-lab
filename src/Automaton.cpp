#include "Automaton.hpp"

Automaton::Automaton(int r, int c)
{
    rows = r;
    cols = c;
    grid = Eigen::ArrayXXi::Zero(r, c);
    grid_temp = Eigen::ArrayXXi::Zero(r, c);

    grid.setRandom();
    grid = (grid > 0).cast<int>(); // Convert to binary (0 or 1)

    cout << "Automaton initialized with " << rows << " rows and " << cols << " columns." << endl;
}

Automaton::~Automaton() {}

void Automaton::step(int (*rule)(int neighbors, int current_state))
{
    // #pragma omp parallel for schedule(static)
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < cols; ++j)
        {
            int neighbors = 0;

            // Count the number of alive neighbors
            for (int di = -1; di <= 1; ++di)
            {
                for (int dj = -1; dj <= 1; ++dj)
                {
                    if (di == 0 && dj == 0)
                        continue;
                    int ni = i + di;
                    int nj = j + dj;
                    if (ni >= 0 && ni < rows && nj >= 0 && nj < cols)
                    {
                        neighbors += grid(ni, nj);
                    }
                }
            }

            grid_temp(i, j) = rule(neighbors, grid(i, j));
        }
    }

    grid.swap(grid_temp);
}

void Automaton::draw(Rectangle rect)
{
    int ratio_w = round(rect.width / cols);
    int ratio_h = round(rect.height / rows);

    int cell_width = min(ratio_w, ratio_h);
    int cell_height = min(ratio_w, ratio_h);

    int offset_x = 0; //(rect.width - (cell_width * cols)) / 2;
    int offset_y = 0; //(rect.height - (cell_height * rows)) / 2;

    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < cols; ++j)
        {
            if (grid(i, j) == 1)
            {
                int x = offset_x + rect.x + j * cell_width;
                int y = offset_y + rect.y + i * cell_height;
                if (grid(i, j) == 1)
                    DrawRectangle(x, y, cell_width, cell_height, WHITE);
                else
                    DrawRectangle(x, y, cell_width, cell_height, BLACK);
            }
        }
    }
}