#include <fstream>
#include <iostream>

int main(int argc, char* argv[]) {

    std::ifstream imgFile(argv[1], std::ios::binary);

    unsigned short width, height;

    imgFile.read((char*)&width, 2);
    imgFile.read((char*)&height, 2);

    long long** sat = new long long*[height + 1];
    for (int i = 0; i <= height; i++) {
        sat[i] = new long long[width + 1];
        for (int j = 0; j <= width; j++) sat[i][j] = 0;
    }

    for (int y = 1; y <= height; y++) {
        long long rowSum = 0;
        for (int x = 1; x <= width; x++) {
            unsigned char pixel;
            imgFile.read((char*)&pixel, 1);
            rowSum += pixel;
            sat[y][x] = rowSum + sat[y - 1][x];
        }
    }
    imgFile.close();

    std::ifstream boxFile(argv[2]);
    if (!boxFile.is_open()) return 1;

    int n;
    if (!(boxFile >> n)) return 0;

    for (int i = 0; i < n; i++) {
        int x1, y1, x2, y2;
        boxFile >> x1 >> y1 >> x2 >> y2;

        if (x1 < 1 || y1 < 1 || x2 > width || y2 > height || x1 > x2 || y1 > y2) {
            std::cout << "wrong box" << std::endl;
        } else {
            long long result =sat[y2][x2] - sat[y1 - 1][x2] - sat[y2][x1 - 1] + sat[y1 - 1][x1 - 1];
            std::cout << result << std::endl;
        }
    }


    for (int i = 0; i <= height; i++) delete[] sat[i];
    delete[] sat;
    boxFile.close();

    return 0;
}