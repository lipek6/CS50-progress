#include "helpers.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int x;
    int y;
} color;

// Convert image to grayscale
void grayscale(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            // Calculate the average color of the pixel
            float average =
                ((image[i][j].rgbtRed + image[i][j].rgbtGreen + image[i][j].rgbtBlue) / 3.0);

            // Round the average color of the pixel
            average = (int) round(average);

            // Turn all channels into the average color, finding a gray shade for it
            image[i][j].rgbtRed = average;
            image[i][j].rgbtGreen = average;
            image[i][j].rgbtBlue = average;
        }
    }
    return;
}

// Reflect image horizontally
void reflect(int height, int width, RGBTRIPLE image[height][width])
{
    // Variable to store info about the pixels that will be lost during the substitution of one side
    RGBTRIPLE substituion_holder;

    for (int i = 0; i < height; i++)
    {
        for (int left = 0; left < width; left++)
        {
            // The right variable comes from right to left while left comes from left to right
            //(left + 1) is used to set right to start at the end of the row. If used (left), right
            // would start outside of the row
            int right = width - (left + 1);
            substituion_holder = image[i][left];

            // Checking if the variables have reached the middle of the row, where they should stop
            if (right == left + 1)
            {
                image[i][left] = image[i][right];
                image[i][right] = substituion_holder;
                break;
            }

            // Iterating through the right portion of the row until the middle
            if (right > (width / 2))
            {
                image[i][left] = image[i][right];
            }

            // Iterating through the left portion of the row until the middle
            if (left < (width / 2))
            {
                image[i][right] = substituion_holder;
            }
        }
    }
    return;
}

// Blur image
void blur(int height, int width, RGBTRIPLE image[height][width])
{
    RGBTRIPLE copy[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            float total_Red = 0.0;
            float total_Green = 0.0;
            float total_Blue = 0.0;

            float average_Red = 0.0;
            float average_Green = 0.0;
            float average_Blue = 0.0;

            float valid_pixel_counter = 0.0;

            for (int x = -1; x < 2; x++)
            {
                for (int y = -1; y < 2; y++)
                {
                    int currentX = j + x;
                    int currentY = i + y;

                    if (currentX >= 0 && currentX < (width) && currentY >= 0 && currentY < (height))
                    {
                        total_Red = total_Red + copy[currentY][currentX].rgbtRed;
                        total_Green = total_Green + copy[currentY][currentX].rgbtGreen;
                        total_Blue = total_Blue + copy[currentY][currentX].rgbtBlue;
                        valid_pixel_counter++;
                    }
                }
            }
            average_Red = total_Red / valid_pixel_counter;
            average_Green = total_Green / valid_pixel_counter;
            average_Blue = total_Blue / valid_pixel_counter;
            image[i][j].rgbtRed = (int) round(average_Red);
            image[i][j].rgbtGreen = (int) round(average_Green);
            image[i][j].rgbtBlue = (int) round(average_Blue);
        }
    }
    return;
}

// Detect edges
void edges(int height, int width, RGBTRIPLE image[height][width])
{
    // Create an imaculated copy of the image
    RGBTRIPLE copy[height][width];

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            copy[i][j] = image[i][j];
        }
    }

    // Declare and assign the kernels
    int Gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int Gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    // Declare the color buffer
    color Red;
    color Green;
    color Blue;

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            Red.x = Red.y = 0;
            Green.x = Green.y = 0;
            Blue.x = Blue.y = 0;

            for (int x = 0; x < 3; x++)
            {
                for (int y = 0; y < 3; y++)
                {
                    int current_x = i - 1 + x;
                    int current_y = j - 1 + y;

                    // Check if it's outside of the image
                    if (current_x < 0 || current_x > height - 1 || current_y < 0 ||
                        current_y > width - 1)
                    {
                        continue;
                    }
                    // Considering Gx
                    Red.x = Red.x + (copy[current_x][current_y].rgbtRed * Gx[x][y]);
                    Green.x = Green.x + (copy[current_x][current_y].rgbtGreen * Gx[x][y]);
                    Blue.x = Blue.x + (copy[current_x][current_y].rgbtBlue * Gx[x][y]);

                    // Considering Gy
                    Red.y = Red.y + (copy[current_x][current_y].rgbtRed * Gy[x][y]);
                    Green.y = Green.y + (copy[current_x][current_y].rgbtGreen * Gy[x][y]);
                    Blue.y = Blue.y + (copy[current_x][current_y].rgbtBlue * Gy[x][y]);
                }
            }
            // Apply the Sobel filter algorithm (√(Gx^2 + Gy^2))
            int Red_result = round(sqrt(pow(Red.x, 2) + pow(Red.y, 2)));
            int Green_result = round(sqrt(pow(Green.x, 2) + pow(Green.y, 2)));
            int Blue_result = round(sqrt(pow(Blue.x, 2) + pow(Blue.y, 2)));

            if (Red_result > 255)
                Red_result = 255;
            if (Green_result > 255)
                Green_result = 255;
            if (Blue_result > 255)
                Blue_result = 255;

            image[i][j].rgbtRed = Red_result;
            image[i][j].rgbtGreen = Green_result;
            image[i][j].rgbtBlue = Blue_result;
        }
    }
    return;
}
