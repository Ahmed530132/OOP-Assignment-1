#include <bits/stdc++.h>
#include "Image_Class.h"
using namespace std;
#define ll long long


void grayScale (Image &image) {
    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            ll avg = 0;
            for (int k = 0; k < 3; ++k) {
                avg += image(i,j,k);
            }
            avg /= 3;
            for (int k = 0; k < 3; ++k) {
                image(i,j,k) = avg;
            }
        }
    }
    cout << "Gray Scale Apllied\n";
}

void flip(Image &image) {

    cout << "\n" << "Directions :" << "\n";
    cout << "1. Horizontally  2. Vertically" << "\n";
    cout << "Choose: ";

    int dir;
    cin >> dir;

    Image flipped(image.width, image.height);

    for (int i = 0; i < image.width; ++i) {
        for (int j = 0; j < image.height; ++j) {
            for (int k = 0; k < 3; ++k) {

                if (dir == 1) {
                    flipped(i,j,k) =
                        image(image.width - 1 - i, j, k);
                }
                else if (dir == 2) {
                    flipped(i,j,k) =
                        image(i, image.height - 1 - j, k);
                }
                else {
                    cout << "Invalid direction!" << "\n";
                }

            }
        }
    }
    image = flipped;
    cout << "Flip Apllied\n";

}

int main() {

    Image image;

    bool loaded = false;

    // MENU
    while (true)
    {
        cout << "\n ===== IMAGE FILTERS =====" << "\n";
        cout << "1. Load Image" << "\n";
        cout << "2. Grayscale" << "\n";
        cout << "3. Flip" << "\n";
        cout << "9. Save" << "\n";
        cout << "0. Exit" << "\n";
        cout << "Choose: ";

        int choice;
        cin >> choice;

        switch (choice)
        {
            case 1: {

                string fileName;
                cout << "Enter image filename: ";
                cin >> fileName;

                image = Image(fileName);

                loaded = true;
                cout << "Image loaded successfully!\n";
                break;
            }
            case 2: {
                if (!loaded) {
                    cout << "Please load an image first!\n";
                    break;
                }
                grayScale(image);
                break;
            }

            case 3: {
                if (!loaded) {
                    cout << "Please load an image first!\n";
                    break;
                }
                flip(image);
                break;
            }

            case 9: {
                if (!loaded) {
                    cout << "Please load an image first!\n";
                    break;
                }
                string outputName;
                cout << "Enter output filename: ";
                cin >> outputName;

                image.saveImage(outputName);

                cout << "Image saved!\n";
                break;
            }

            case 0:
                return 0;

            default:
                cout << "Invalid choice!\n";
        }
    }
}