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

// Convert image to sepia
void sepia(int height, int width, RGBTRIPLE image[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            float Rs = .393 * image[i][j].rgbtRed + .769 * image[i][j].rgbtGreen +
                       .189 * image[i][j].rgbtBlue;
            float Gs = .349 * image[i][j].rgbtRed + .686 * image[i][j].rgbtGreen +
                       .168 * image[i][j].rgbtBlue;
            float Bs = .272 * image[i][j].rgbtRed + .534 * image[i][j].rgbtGreen +
                       .131 * image[i][j].rgbtBlue;

            if (Rs > 255)
            {
                Rs = 255;
            }
            if (Gs > 255)
            {
                Gs = 255;
            }
            if (Bs > 255)
            {
                Bs = 255;
            }
            Rs = (int) round(Rs);
            Gs = (int) round(Gs);
            Bs = (int) round(Bs);

            image[i][j].rgbtRed = Rs;
            image[i][j].rgbtGreen = Gs;
            image[i][j].rgbtBlue = Bs;
        }
    }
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
