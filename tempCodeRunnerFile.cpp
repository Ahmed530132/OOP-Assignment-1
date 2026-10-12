void crop (Image &image) {
    int x, y, w, h;

    while (true) {
        cout << "Image dimensions: " << image.width << " x " << image.height << endl;
        cout << "Enter x, y, width, and height: ";
        cin >> x >> y >> w >> h;

        if (x >= 0 && y >= 0 && w > 0 && h > 0 &&
            x < image.width && y < image.height &&
            w <= image.width - x && h <= image.height - y) {
            break;
        }

        cout << "Invalid crop dimensions! Please try again." << endl;
        cout << "x must be between 0 and " << image.width - 1 << endl;
        cout << "y must be between 0 and " << image.height - 1 << endl;
        cout << "Width must be between 1 and " << image.width << endl;
        cout << "Height must be between 1 and " << image.height << endl;
        cout << "Make sure the crop fits inside the image." << endl;
    }

    Image cropped(w, h);

    for (int i = 0; i < w; i++) {
        for (int j = 0; j < h; j++) {
            for (int k = 0; k < 3; k++) {
                cropped(i, j, k) = image(i + x, j + y, k);
            }
        }
    }
    image = cropped;
    cout << "Crop Applied" << endl;
}