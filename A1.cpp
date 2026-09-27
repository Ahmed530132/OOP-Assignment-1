#include <bits/stdc++.h>
#include "Image_Class.h"
using namespace std;
#define ll long long

void BlackWhite (Image& image){
 for (int i = 0;i <image.width;i++){
    for(int j = 0;j <image.height;j++){
        for (int k = 0;k< image.channels;k++){
          if ((image (i,j,0) + image (i,j,1) + image (i,j,2)) / 3 >= 89){
            image (i,j,k) = 255 ;
          }
          else{
            image (i,j,k) = 0;
          }
        }
    }

}
cout << "Black/White Applied \n " ;
}

void Rotate(Image& image, Image& image2, int angle){
    if (angle != 90 && angle != 180 && angle != 270)
    {
        cout << "Incorrect choice. Choose 90, 180, or 270." << endl;
        return;
    }

    for (int i = 0; i < image.width; i++)
    {
        for (int j = 0; j < image.height; j++)
        {
            for (int k = 0; k < image.channels; k++)
            {
                if (angle == 90)
                {
                    image2(image.height - 1 - j, i, k) = image(i, j, k);
                }
                else if (angle == 180)
                {
                    image2(image.width - 1 - i, image.height - 1 - j, k) = image(i, j, k);
                }
                else if (angle == 270)
                {
                    image2(j, image.width - 1 - i, k) = image(i, j, k);
                }
            }
        }
    }
    cout << "Rotation Applied \n" ;
}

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
    int dir;
    while (true) {
        cout << "\n" << "Directions :" << "\n";
        cout << "1. Horizontally  2. Vertically" << "\n";
        cout << "Choose: ";
        cin >> dir;
        if (dir != 1 && dir != 2) {
            cout << "Invalid Direction \n";
            continue;
        }
        break;
    }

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
            }
        }
    }
    image = flipped;
    cout << "Flip Apllied\n";

}

void invert(Image &image) {
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            for (int k = 0; k < 3; k++) {


                image(i,j,k) = 255 - image(i,j,k);
            }
        }
    }
    cout << "Invert Apllied\n";
}
void Darken_lighten(Image &image){
    int x;
    while (true) {
        cout << "\n" << " dim or lighten :" << "\n";
        cout << "1. dim  2. lighten" << "\n";
        cout << "Choose: ";
        cin >> x;
        if (x != 1 && x != 2) {
            cout << "Invalid Input \n";
            continue;
        }
        break;
    }
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            for (int k = 0; k < 3; k++) {
                if (x == 1) {
                    image(i,j,k)=image(i,j,k)*0.5;

                }
                else if (x == 2) {
                    image(i, j, k) = min(255,int(image(i, j, k) * 1.5));
                }
            }
        }
    }
    cout << "Darken_Lightened Applied\n";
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
        cout << "4. Rotate" <<"\n" ;
        cout <<"5. Black and white" <<"\n" ;
        cout <<"6. Invert Image" <<"\n" ;
        cout <<"7. Darken_Lighten" <<"\n" ;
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
                string path = "SampleImages/" + fileName + ".jpg";
                image = Image(path);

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

            case 4: {
                Image image2;
                int angle;
                if (!loaded) {
                    cout << "Please load an image first!\n";
                    break;
                }
                    cout << "Enter rotation angle: ";
                    cin >> angle;
                    if (angle == 90 || angle == 270){
                     image2 = Image(image.height, image.width);
                     }
                    else if (angle == 180){
                     image2 = Image(image.width, image.height);
                     }
                
                
                Rotate(image,image2,angle) ;
                image = image2;
                break;
            }

            case 5: {
                if (!loaded) {
                    cout << "Please load an image first!\n";
                    break;
                }

              BlackWhite(image) ;
              break;
            }
            case 6: {
                if (!loaded) {
                    cout << "Please load an image first!\n";
                    break;
                }
                invert(image);
                break;
            }
            case 7: {
                if (!loaded) {
                    cout << "Please load an image first!\n";
                    break;
                }
                Darken_lighten(image);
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
                string path2 = outputName + ".jpg" ;

                image.saveImage(path2);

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