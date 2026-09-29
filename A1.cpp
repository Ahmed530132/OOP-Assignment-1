/**
* CS213 - Object-Oriented Programming
 * Assignment 1 - Part 1
 * Faculty of Computing and AI, Cairo University
 * Instructor: Dr. Mohammad El-Ramly
 * Section: [SectionNum]
 *
 * Team Members:
 *   1. Ahmed Mohamed Abd-Elmaksoud Mohamed   - ID: 20250059
 *   2. Adel Sherif Adel Mahmoud              - ID: 20250336
 *   3. Moaz Medhat Sobhy                     - ID: 20250652
 *   4. Jana Hasan Youssef Abd-Elshafey       - ID: 20251099
 *
 * Work Breakdown (Filters):
 *   Ahmed - Filter 1: Grayscale Conversion
 *   Ahmed - Filter 5: Flip Image
 *   Adel  - Filter 2: Black & White
 *   Adel  - Filter 6: Rotate Image
 *   Moaz  - Filter 3: Invert Image
 *   Moaz  - Filter 7: Darken and Lighten
 *   Jana  - Filter 4: Adding a Frame
 *   Jana  - Filter 8: Resizing Images
 *
 * Menu / Load / Save: All team
 */

#include <bits/stdc++.h>
#include "Image_Class.h"
using namespace std;
#define ll long long


void resize(Image& image){
    int inputOption, newWidth, newHeight;
    double newRatio, widthRatio, heightRatio;
    Image newImage; 
    cout << "Enter: 1. New dimensions  2. Ratio \n";
    if (!(cin >> inputOption)) {
        cout << "Invalid format! \n" << "Integer is the only supported format \n";
        return;
    }
    while(inputOption != 1 && inputOption != 2){
        cout << "Invalid input! \n" << "Please, enter a valid option: 1. New dimensions  2. Ratio \n";
        if (!(cin >> inputOption)) {
        cout << "Invalid format! \n" << "Integer is the only supported format \n";
        return;
        }
    }
    if (inputOption == 1){
        cout << "Please, enter new width: \n";
        if (!(cin >> newWidth)) {
        cout << "Invalid format! \n" << "Integer is the only supported format \n";
        return;
        }
        while (newWidth <= 0){
            cout << "Invalid dimension!\n" << "Please, enter a valid new width \n";
            if (!(cin >> newWidth)) {
                cout << "Invalid format! \n" << "Integer is the only supported format \n";
                return;
            }
        } 
        cout << "Please, enter new height: \n";
        if (!(cin >> newHeight)) {
            cout << "Invalid format! \n" << "Integer is the only supported format \n";
            return;
        }
        while (newHeight <= 0){
            cout << "Invalid dimension!\n" << "Please, enter a valid new height \n";
            if (!(cin >> newHeight)) {
                cout << "Invalid format! \n" << "Integer is the only supported format \n";
                return;
            }
        }
        newImage = Image(newWidth,newHeight); 
        widthRatio = double(image.width) / newWidth;
        heightRatio = double(image.height) / newHeight;
    }
    else if (inputOption == 2){
        cout << "Please, enter new ratio: \n";
        if (!(cin >> newRatio)) {
        cout << "Invalid format! \n" << "Integer/float are the only supported formats \n";
        return;
        }
        while (newRatio <= 0){
            cout << "Invalid ratio!\n" << "Please, enter a valid new ratio \n";
            if (!(cin >> newRatio)) {
                cout << "Invalid format! \n" << "Integer/float are the only supported formats \n";
                return;
            }
        }
        widthRatio = heightRatio = 1 / newRatio;
        newImage = Image(round(newRatio * image.width), round(newRatio * image.height));
        
    }
    for (int i = 0; i < newImage.width; i++){
        for (int j = 0; j < newImage.height; j++){
            int oldI = min(int(round(i * widthRatio)), image.width - 1);
            int oldJ = min(int(round(j * heightRatio)), image.height - 1);
            for (int k = 0; k < image.channels; k++){
                newImage(i,j,k) = image(oldI, oldJ, k);
            }
        }
    }
    image = newImage;
    cout << "Resize Applied \n";
}

void frame (Image& image){

    int designPreference, colourPreference;
    short R, G, B;

    cout << "Select frame design: 1. Fancy  2. Simple \n";

    while (true) { 
        if (!(cin >> designPreference)) { 
            cout << "Invalid format! \n" << "Integer is the only supported format.\n";
            return; 
        }
        if (designPreference != 1 && designPreference != 2){
            cout << "The design you entered isn't supported! \n" << "Please, enter a valid design: \n";
            cout << "1. Fancy  2. Simple \n";
            continue;
        }
        break;    
    }

    cout << "Choose a colour: 1. Red  2. Black  3. Green  4. Blue  5. Gold  6. White \n";

    while (true) {
        if (!(cin >> colourPreference)) { 
            cout << "Invalid format! \n" << "Integer is the only supported format.\n";
            return; 
        }
        if (colourPreference > 6 || colourPreference < 1){
            cout << "The colour you entered isn't supported! \n" << "Please, enter a valid colour: \n";
            cout << "1. Red  2. Black  3. Green  4. Blue  5. Gold  6. White \n";
            continue;
        }
        break;    
    }

    switch (colourPreference) {
        case 1: R = 255; G = 0; B = 0; break;
        case 2: R = 0; G = 0; B = 0; break;
        case 3: R = 0; G = 255; B = 0; break;
        case 4: R = 0; G = 0; B = 255; break;
        case 5: R = 255; G = 215; B = 0; break;
        case 6: R = 255; G = 255; B = 255; break;
    }
    int size = min(image.height, image.width) / 40;

    if (size < 1) size = 1;

    for (int i = 0; i < image.width; i++){
        for (int j = 0; j < image.height; j++){
            if ((i < size || j < size)  || (i >= (image.width - size) || j >= (image.height - size))){
                image.setPixel(i,j,0,R);
                image.setPixel(i,j,1,G);
                image.setPixel(i,j,2,B);
            }
        }
    }

    if (designPreference == 1){
        for (int i = 0; i < image.width; i++){
            for (int j = 0; j < image.height; j++){
                for (int k = 3; k <= 7; k += 2){
                    if ((i < (size * k) && i > (size * (k - 1)) && j < (size * k)) || (j < (size * k) && j > (size * (k - 1)) && i < (size * k))){
                        image.setPixel(i,j,0,R);
                        image.setPixel(i,j,1,G);
                        image.setPixel(i,j,2,B);
                        for (short l = 0; l < image.channels; l++){
                            image(image.width - 1 - i, image.height - 1 - j, l) = image(i,j,l);
                        }
                    }
                    if ((i > (image.width - (size * k)) && i < (image.width - (size * (k - 1))) && j < (size * k)) || (j < (size * k) && j > (size * (k - 1)) && i > (image.width - (size * k)))){
                        image.setPixel(i,j,0,R);
                        image.setPixel(i,j,1,G);
                        image.setPixel(i,j,2,B);
                        for (short l = 0; l < image.channels; l++){
                            image(image.width - 1 - i, image.height - 1 - j, l) = image(i,j,l);
                        }
                    }
                }
            }
        }
    }
    cout << "Frame Applied \n";
}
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
    image = image2;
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
    cout << "Grayscale Applied\n";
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
    cout << "Flip Applied\n";

}

void invert(Image &image) {
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {
            for (int k = 0; k < 3; k++) {


                image(i,j,k) = 255 - image(i,j,k);
            }
        }
    }
    cout << "Invert Applied\n";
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
        cout <<"8. Resize" <<"\n" ;
        cout <<"9. Frame" <<"\n" ;
        cout << "10. Save" << "\n";
        cout << "0. Exit" << "\n";
        cout << "Choose (0 -> 10): ";

        int choice;
        cin >> choice;

        switch (choice)
        {
            case 1: {

                string fileName;
                cout << "Enter image filename: ";
                cin >> fileName;
                string path = "SampleImages/" + fileName;
                if (fileName.find('.') == string :: npos) {
                    path += ".jpg";
                }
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
                
                while (true) {
                    cout << "Enter rotation angle: (90, 180, 270)";
                    cin >> angle;
                    if (angle != 90 && angle != 180 && angle != 270) {
                        cout << "Invalid Input!\n";
                        continue;
                    }
                    break;
                }
                if (angle == 90 || angle == 270) {
                    image2 = Image(image.height, image.width);
                }
                else if (angle == 180) {
                    image2 = Image(image.width, image.height);
                }

                Rotate(image,image2,angle) ;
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
            case 8: {
                if (!loaded) {
                    cout << "Please load an image first!\n";
                    break;
                }
                resize(image);
                break;
            }
            case 9: {
                if (!loaded) {
                    cout << "Please load an image first!\n";
                    break;
                }
                frame(image);
                break;
            }
            case 10: {
                if (!loaded) {
                    cout << "Please load an image first!\n";
                    break;
                }
                int exOption;
                string outputName, extensionPreference;
                cout << "Enter output filename: \n";
                cin >> outputName;
                cout << "Enter output extension: 1. jpg  2. jpeg  3. bmp  4. png \n";
                cin >> exOption;
                while(exOption < 1 || exOption > 4){
                    cout << "Invalid choice! \n";
                    cout << "Please, enter valid output extension: 1. jpg  2. jpeg  3. bmp  4. png \n";
                    cin >> exOption;
                }
                switch (exOption) {
                    case 1: extensionPreference = "jpg"; break;
                    case 2: extensionPreference = "jpeg"; break;
                    case 3: extensionPreference = "bmp"; break;
                    case 4: extensionPreference = "png"; break;
                }
                string path2 = outputName + "." + extensionPreference;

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
