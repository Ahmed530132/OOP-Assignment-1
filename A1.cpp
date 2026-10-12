/**
* CS213 - Object-Oriented Programming
 * Assignment 1 - Part 1
 * Faculty of Computing and AI, Cairo University
 * Instructor: Dr. Mohammad El-Ramly
 * Section: [S33, S34]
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

#include <cmath>
#include <vector>
#include <bits/stdc++.h>
#include "Image_Class.h"
using namespace std;
#define ll long long

void oilPainting(Image& image) {
    int radius, levels;

    cout << "Enter brush radius (1 - 10, recommended 3): ";
    if (!(cin >> radius)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid format! \nInteger is the only supported format \n";
        return;
    }
    while (radius < 1 || radius > 10) {
        cout << "Invalid radius! \nPlease, enter a value between 1 and 10: ";
        if (!(cin >> radius)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid format! \nInteger is the only supported format \n";
            return;
        }
    }

    cout << "Enter intensity levels (5 - 255, recommended 30; higher = smoother sky/water): ";
    if (!(cin >> levels)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid format! \nInteger is the only supported format \n";
        return;
    }
    while (levels < 5 || levels > 255) {
        cout << "Invalid levels! \nPlease, enter a value between 5 and 255: ";
        if (!(cin >> levels)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid format! \nInteger is the only supported format \n";
            return;
        }
    }

    Image result(image.width, image.height);

    vector<int> count(levels), sumR(levels), sumG(levels), sumB(levels);

    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {

            fill(count.begin(), count.end(), 0);
            fill(sumR.begin(), sumR.end(), 0);
            fill(sumG.begin(), sumG.end(), 0);
            fill(sumB.begin(), sumB.end(), 0);

            for (int x = i - radius; x <= i + radius; x++) {
                for (int y = j - radius; y <= j + radius; y++) {
                    if (x < 0 || y < 0 || x >= image.width || y >= image.height)
                        continue;

                    int R = image(x, y, 0);
                    int G = image(x, y, 1);
                    int B = image(x, y, 2);

                    int intensity = (R + G + B) / 3;
                    int bucket = intensity * levels / 256;

                    count[bucket]++;
                    sumR[bucket] += R;
                    sumG[bucket] += G;
                    sumB[bucket] += B;
                }
            }

            int best = 0;
            for (int b = 1; b < levels; b++) {
                if (count[b] > count[best]) best = b;
            }

            result(i, j, 0) = sumR[best] / count[best];
            result(i, j, 1) = sumG[best] / count[best];
            result(i, j, 2) = sumB[best] / count[best];
        }
    }

    image = result;
    cout << "Oil Painting Applied \n";
}
void blur (Image& image){
    Image newImage = image, newHorizontal = image;
    int blurLevel;
    cout << "Enter your desired blur level on a scale from 1 -> 100: \n";
    while(true){
        if (!(cin >> blurLevel)){
        cout << "Invalid format! \n" << "Integer is the only supported format. \n";
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Please, enter a valid blur level on a scale from 1 -> 100: \n";
        continue;
        }
        if (blurLevel < 1 || blurLevel > 100){
        cout << "Invalid blur level! \n" << "Please, enter a valid blur level on a scale from 1 -> 100: \n";
        continue;
        }
        break;
    }
    for (int j = 0; j < image.height; j++){
        for (int k = 0; k < image.channels; k++){
            int sum = 0, count = 0;
            for (int x = 0; x <= blurLevel; x++){
                if (x < image.width){                
                    sum += image(x,j,k);
                    count++;
                }
            }
            newHorizontal(0, j, k) = sum / count;
            for (int i = 1; i < image.width; i++){
                int prev_i = i - blurLevel - 1;
                int fol_i = i + blurLevel;
                if (prev_i >= 0){
                    sum -= image(prev_i,j,k);
                    count--;
                }
                if (fol_i < image.width){
                    sum += image(fol_i,j,k);
                    count++;
                }
                newHorizontal(i,j,k) = sum / count;
            }
            
        }
    }
    for (int i = 0; i < image.width; i++){
        for (int k = 0; k < image.channels; k++){
            int sum = 0, count = 0;
            for (int y = 0; y <= blurLevel; y++){
                if (y < image.height){
                    sum += newHorizontal(i, y, k);
                    count++;
                }
            }
            newImage(i,0,k) = sum / count;
            for (int j = 1; j < image.height; j++){
                int prev_j = j - blurLevel - 1;
                int fol_j = j + blurLevel;
                if (prev_j >= 0){
                    sum -= newHorizontal(i,prev_j,k);
                    count--;
                }
                if (fol_j < image.height){
                    sum += newHorizontal(i,fol_j,k);
                    count++;
                }
                newImage(i,j,k) = sum / count;
            }
        }
    }
    image = newImage;
    cout << "Blur Applied \n";
    return;
}
void infraRed (Image& image){
    for (int i = 0; i < image.width; i++){
        for (int j = 0; j < image.height; j++){
            int newGreen = 255 - image(i,j,1), newBlue = 255 - image(i,j,2);
            image.setPixel(i,j,0, 255);
            image.setPixel(i,j,1, newGreen);
            image.setPixel(i,j,2, newBlue);
        }
    }
    cout << "Infrared Applied \n";
    return;
}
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
void resizeToDimensions(Image& image, int newWidth, int newHeight) {  // New Resize function for the merge filter

    double widthRatio = double(image.width) / newWidth;
    double heightRatio = double(image.height) / newHeight;

    Image newImage(newWidth, newHeight);

    for (int i = 0; i < newImage.width; i++) {
        for (int j = 0; j < newImage.height; j++) {

            int oldI = min(int(round(i * widthRatio)),image.width - 1);
            int oldJ = min(int(round(j * heightRatio)),image.height - 1);

            for (int k = 0; k < image.channels; k++) {
                newImage(i, j, k) = image(oldI, oldJ, k);
            }
        }
    }

    image = newImage;
}
void merge (Image &image) {
    Image second_image;
    string fileName;
    cout << "Enter New Image Filename: ";
    cin >> fileName;
    string path = "SampleImages/" + fileName;
    if (fileName.find('.') == string :: npos) {
        path += ".jpg";
    }
    second_image = Image(path);

    if (image.width == second_image.width && image.height == second_image.height) {
        Image result(image.width,image.height);
        for (int i = 0; i < image.width; ++i) {
            for (int j = 0; j < image.height; ++j) {
                for (int k = 0; k < 3; ++k) {
                    result(i,j,k) = (image(i,j,k) + second_image(i,j,k)) / 2;
                }
            }
        }
        image = result;
        cout << "Merge Applied\n";
    }
    else {
        cout << "Images have different sizes.\n";
        int choice = 0;
        while (true) {
            cout << "1. Resize to biggest dimensions\n";
            cout << "2. Merge common area\n";
            cout << "Choose:";
            cin >> choice;
            if (choice != 1 && choice != 2) {
                cout << "Invalid Choice!\n";
                continue;
            }
            break;
        }
        if (choice == 1) {
            int max_width = max(image.width, second_image.width);
            int max_height = max(image.height, second_image.height);

            resizeToDimensions(image,max_width,max_height);
            resizeToDimensions(second_image,max_width,max_height);

            Image result(max_width,max_height);

            for (int i = 0; i < max_width; ++i) {
                for (int j = 0; j < max_height; ++j) {
                    for (int k = 0; k < 3; ++k) {
                        result(i,j,k) = (image(i,j,k) + second_image(i,j,k)) / 2;
                    }
                }
            }
            image = result;
            cout << "Merge Applied\n";
        }

        else if (choice == 2) {
            int min_width = min(image.width, second_image.width);
            int min_height = min(image.height, second_image.height);

            Image result(min_width,min_height);
            for (int i = 0; i < min_width; ++i) {
                for (int j = 0; j < min_height; ++j) {
                    for (int k = 0; k < 3; ++k) {
                        result(i,j,k) = (image(i,j,k) + second_image(i,j,k)) / 2;
                    }
                }
            }
            image = result;
            cout << "Merge Applied\n";
        }
    }
}
void sunlight(Image& image) {
    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {

            int R = image(i, j, 0);
            int G = image(i, j, 1);
            int B = image(i, j, 2);

            double l = 0.299 * R + 0.587 * G + 0.114 * B;

            double factor = l / 255.0;

            int newR = R + 30 * factor;
            int newG = G + 20 * factor;
            int newB = B - 15 * factor;

            newR = min(255, max(0, newR));
            newG = min(255, max(0, newG));
            newB = min(255, max(0, newB));

            image(i, j, 0) = newR;
            image(i, j, 1) = newG;
            image(i, j, 2) = newB;
        }
    }

    cout << "Sunlight Applied\n";
}
void TV(Image& image){
    for (int i = 0;i <image.width;i++){
        for(int j = 0;j <image.height;j++){
            for (int k = 0;k< image.channels;k++){
                if (j % 10 < 5){
                    image(i,j,k) = 0;
            }
        }
    }
}
cout << "TV Lines Applied" <<endl; ;
}
void EdgeDetect(Image& image)
{
    for (int i = 0; i < image.width; i++)
    {
        for (int j = 0; j < image.height; j++)
        {
            int avg = (image(i, j, 0) + image(i, j, 1) + image(i, j, 2)) / 3;
            image(i, j, 0) = avg;
            image(i, j, 1) = avg;
            image(i, j, 2) = avg;
        }
    }

    Image image2(image.width, image.height);

    for (int i = 0; i < image.width; i++)
    {
        for (int j = 0; j < image.height; j++)
        {
            image2(i, j, 0) = 255;
            image2(i, j, 1) = 255;
            image2(i, j, 2) = 255;
        }
    }

    int limit = 17;

    for (int i = 0; i < image.width - 1; i++)
    {
        for (int j = 0; j < image.height - 1; j++)
        {
            int c = image(i, j, 0);
            int r = image(i + 1, j, 0);
            int b = image(i, j + 1, 0);

            int diff1 = abs(c - r);
            int diff2 = abs(c - b);

            if (diff1 > limit || diff2 > limit)
            {
                image2(i, j, 0) = 0;
                image2(i, j, 1) = 0;
                image2(i, j, 2) = 0;
            }
        }
    }

    image = image2;
    cout << "Edge Detection Applied" << endl;
}
void Skewing (Image &image) {
    int angle;
    cout << "Enter the degree of skewness\n";
    cin >> angle;

    double radians = angle * acos(-1.0) / 180.0;
    double shear = tan(radians);

    int extraWidth = ceil(image.height * abs(shear));
    int newWidth = image.width + extraWidth;

    int offset = (shear < 0) ? extraWidth : 0;

    Image result(newWidth,image.height);

    for (int i = 0; i < newWidth; ++i) {
        for (int j = 0; j < image.height; ++j) {
            int oldX = round(i - offset - (image.height - j) * shear);

            if (oldX >= 0 && oldX < image.width) {
                for (int k = 0; k < 3; k++)
                    result(i, j, k) = image(oldX, j, k);
            }
            else {
                for (int k = 0; k < 3; k++)
                    result(i, j, k) = 255;
            }
        }
    }
    image = result;
    cout << "Skewing Applied" << endl;
}
void crop(Image& image) {
    int x, y, w, h;

    while (true) {
        cout << "Image dimensions: " << image.width << " x " << image.height << endl;
        cout << "Enter x, y, width, and height: ";

        if (!(cin >> x >> y >> w >> h)) {
            cout << "Please enter numbers only." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        if (x >= 0 && y >= 0 && w > 0 && h > 0 &&
            x < image.width && y < image.height &&
            w <= image.width - x && h <= image.height - y) {
            break;
        }

        cout << "Invalid dimensions. Please try again." << endl;
    }

    Image cropped(w, h);

    for (int i = 0; i < w; i++) {
        for (int j = 0; j < h; j++) {
            for (int k = 0; k < 3; k++) {
                cropped(i, j, k) = image(x + i, y + j, k);
            }
        }
    }

    image = cropped;
    cout << "Crop applied successfully!" << endl;
}
void purple (Image &image) {

    for (int i = 0; i < image.width; i++) {
        for (int j = 0; j < image.height; j++) {

            image(i, j, 0) = static_cast<unsigned char>(
                min(255, static_cast<int>(image(i, j, 0) * 0.6))
            );

            image(i, j, 1) = static_cast<unsigned char>(
                min(255, static_cast<int>(image(i, j, 1) * 0.3))
            );

            image(i, j, 2) = static_cast<unsigned char>(
                min(255, static_cast<int>(image(i, j, 2) * 1.5))
            );
        }
    }
    cout << "Purple Applied" << endl;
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
        cout << "5. Black and white" <<"\n" ;
        cout << "6. Invert Image" <<"\n" ;
        cout << "7. Darken_Lighten" <<"\n" ;
        cout << "8. Resize" <<"\n" ;
        cout << "9. Frame" <<"\n" ;
        cout << "10. Merge" <<"\n" ;
        cout << "11. Sunlight" << "\n";
        cout << "12. TV Lines" <<"\n" ;
        cout << "13. Edge Detection" <<"\n" ;
        cout << "14. Blur Effect" <<"\n" ;
        cout << "15. Infrared Image" <<"\n" ;
        cout << "16. Skewing" <<"\n" ;
        cout << "17. Oil Painting" <<"\n" ;
        cout << "18. Crop" <<"\n" ;
        cout << "19. Purple tint" <<"\n" ;
        cout << "20. Save" << "\n";
        cout << "0. Exit" << "\n";
        cout << "Choose (0 -> 20): ";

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
                merge(image);
                break;
            }
            case 11: {
                if (!loaded) {
                    cout << "Please load an image first!\n";
                    break;
                }
                sunlight(image);
                break;
            }
            
            case 12: {
                if (!loaded) {
                cout << "Please load an image first!\n";
                break;
                }
                TV(image);
                break;
            }
            
            case 13: {
                if (!loaded) {
                cout << "Please load an image first!\n";
                break;
                }
                EdgeDetect(image) ;
                break;
            }
            case 14: {
                if (!loaded) {
                    cout << "Please load an image first!\n";
                    break;
                }
                blur(image);
                break;
            }
            case 15: {
                if (!loaded) {
                    cout << "Please load an image first!\n";
                    break;
                }
                infraRed(image);
                break;
            }
            case 16: {
                if (!loaded) {
                    cout << "Please load an image first!\n";
                    break;
                }
                Skewing(image);
                break;
            }
            case 17: {
                if (!loaded) {
                    cout << "Please load an image first!\n";
                    break;
                }
                oilPainting(image);
                break;
            }
            case 18: {
                if (!loaded) {
                    cout << "Please load an image first!\n";
                    break;
                }
                crop(image);
                break;
            }
            case 19: {
                if (!loaded) {
                    cout << "Please load an image first!\n";
                    break;
                }
                purple(image);
                break;
            }
            case 20: {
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
