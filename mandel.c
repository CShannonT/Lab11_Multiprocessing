/// 
//  mandel.c
//  Based on example code found here:
//  https://users.cs.fiu.edu/~cpoellab/teaching/cop4610_fall22/project3.html
//
//  Converted to use jpg instead of BMP and other minor changes
//  
///
#include <stdlib.h>
#include <stdio.h>
#include <unistd.h>
#include <pthread.h>
#include "jpegrw.h"

#define STRINGLENGTH 20

// local routines
static int iteration_to_color( int i, int max );
static int iterations_at_point( double x, double y, int max );
static void compute_image( imgRawImage *img, double xmin, double xmax,
									double ymin, double ymax, int max, int threadCount);
//static void show_help_mandel();
void *imageIterate(void* structPointer);

typedef struct {
	double xstart;
	double xend;
	//Zero can be used for ymin. Each thread will generate bottom up in a specified x range.
	imgRawImage* img;
	double xmin;
	double xmax;
	double ymin; 
	double ymax; 
	int max;
} sectorData;

int mandel(double x_center, double y_center, double x_scale, double y_scale, int currentIteration, int threadCount)
{
	//char c;

	// These are the default configuration values used
	// if no command line arguments are given.
	char *outfile = malloc(sizeof(char)*STRINGLENGTH);
	snprintf(outfile, sizeof(char)*STRINGLENGTH, "mandel%d.jpg", currentIteration);
	double xcenter = x_center;
	double ycenter = y_center;
	double xscale = x_scale;
	double yscale = y_scale; // calc later
	int    image_width = 1000;
	int    image_height = 1000;
	int    max = 1000;

	// For each command line argument given,
	// override the appropriate configuration value.

	/**while((c = getopt(argc,argv,"x:y:s:W:H:m:o:h"))!=-1) {
		switch(c) 
		{
			case 'x':
				xcenter = atof(optarg);
				break;
			case 'y':
				ycenter = atof(optarg);
				break;
			case 's':
				xscale = atof(optarg);
				break;
			case 'W':
				image_width = atoi(optarg);
				break;
			case 'H':
				image_height = atoi(optarg);
				break;
			case 'm':
				max = atoi(optarg);
				break;
			case 'o':
				outfile = optarg;
				break;
			case 'h':
				show_help_mandel();
				exit(1);
				break;
		}
	}*/

	// Calculate y scale based on x scale (settable) and image sizes in X and Y (settable)
	yscale = xscale / image_width * image_height;

	// Display the configuration of the image.
	printf("mandel: x=%lf y=%lf xscale=%lf yscale=%1f max=%d outfile=%s\n",xcenter,ycenter,xscale,yscale,max,outfile);

	// Create a raw image of the appropriate size.
	imgRawImage* img = initRawImage(image_width,image_height);

	// Fill it with a black
	setImageCOLOR(img,0);

	// Compute the Mandelbrot image
	compute_image(img,xcenter-xscale/2,xcenter+xscale/2,ycenter-yscale/2,ycenter+yscale/2,max, threadCount);

	// Save the image in the stated file.
	storeJpegImageFile(img,outfile);

	// free the mallocs
	freeRawImage(img);

	free(outfile);
	return 0;
}


/*
Return the number of iterations at point x, y
in the Mandelbrot space, up to a maximum of max.
*/

int iterations_at_point( double x, double y, int max )
{
	double x0 = x;
	double y0 = y;

	int iter = 0;

	while( (x*x + y*y <= 4) && iter < max ) {

		double xt = x*x - y*y + x0;
		double yt = 2*x*y + y0;

		x = xt;
		y = yt;

		iter++;
	}

	return iter;
}

/*
Compute an entire Mandelbrot image, writing each point to the given bitmap.
Scale the image to the range (xmin-xmax,ymin-ymax), limiting iterations to "max"
*/

void compute_image(imgRawImage* img, double xmin, double xmax, double ymin, double ymax, int max, int maxThreads)
{
	//int i,j;
	pthread_t threads[maxThreads]; //Initalize array of threads to use.
	sectorData structArray[maxThreads];
	int width = img->width;
	int height = img->height;

	for (int i = 0; i < maxThreads; i++) {
		//Check these x-value math.
		structArray[i].xstart = i*(width/maxThreads);
		structArray[i].xend = (i+1)*(width/maxThreads);
		//No ymin, its preset to 0 in the image generation method.
		structArray[i].ymax = height;
		structArray[i].img = img;
		//Fill in with method parameters.
		structArray[i].xmin = xmin;
		structArray[i].xmax = xmax;
		structArray[i].ymin = ymin;
		structArray[i].ymax = ymax;
		structArray[i].max = max;
		printf("xstart: %f, xend: %f\n", structArray[i].xstart, structArray[i].xend);
		printf("ymin: %f, ymax: %f\n", structArray[i].ymin, structArray[i].ymax);
		//Now that the struct is set up, create the thread.
		if (pthread_create(&threads[i], NULL, imageIterate, &structArray[i]) != 0) {
            perror("Thread failed to be created.\n");
            exit(1);
        }
		//Thread is now running.
	}
	//Create all threads before waiting to join. CHECK THIS
	for (int i = 0; i < maxThreads; i++) {
		pthread_join(threads[i], NULL);
	}

	// For every pixel in the image...

	/*for(j=0;j<height;j++) { //J = y

		for(i=0;i<width;i++) { //i = x

			// Determine the point in x,y space for that pixel.
			double x = xmin + i*(xmax-xmin)/width;
			double y = ymin + j*(ymax-ymin)/height;

			// Compute the iterations at that point.
			int iters = iterations_at_point(x,y,max);

			// Set the pixel in the bitmap.
			setPixelCOLOR(img,i,j,iteration_to_color(iters,max));
		}
	}*/
}


/*
Convert a iteration number to a color.
Here, we just scale to gray with a maximum of imax.
Modify this function to make more interesting colors.
*/
int iteration_to_color( int iters, int max )
{
	int color = 0xFFFFFF*iters/(double)max;
	return color;
}


// Show help message - Not used here
/*void show_help_mandel()
{
	printf("Use: mandel [options]\n");
	printf("Where options are:\n");
	printf("-m <max>    The maximum number of iterations per point. (default=1000)\n");
	printf("-x <coord>  X coordinate of image center point. (default=0)\n");
	printf("-y <coord>  Y coordinate of image center point. (default=0)\n");
	printf("-s <scale>  Scale of the image in Mandlebrot coordinates (X-axis). (default=4)\n");
	printf("-W <pixels> Width of the image in pixels. (default=1000)\n");
	printf("-H <pixels> Height of the image in pixels. (default=1000)\n");
	printf("-o <file>   Set output file. (default=mandel.bmp)\n");
	printf("-h          Show this help text.\n");
	printf("\nSome examples are:\n");
	printf("mandel -x -0.5 -y -0.5 -s 0.2\n");
	printf("mandel -x -.38 -y -.665 -s .05 -m 100\n");
	printf("mandel -x 0.286932 -y 0.014287 -s .0005 -m 1000\n\n");
}*/


//My new method, pass in sectordata struct
void *imageIterate(void* structPointer) {
	int i,j;
	sectorData* data = (sectorData*) structPointer; //Dereference pointer

	for(j=0;j<(data->img->height);j++) { //J = y

		for(i=(data->xstart); i<(data->xend); i++) { //i = x

			// Determine the point in x,y space for that pixel.
			double x = (data->xmin) + i*((data->xmax)-(data->xmin))/(data->img->width);
			double y = (data->ymin) + j*((data->ymax)-(data->ymin))/(data->img->height);

			// Compute the iterations at that point.
			int iters = iterations_at_point(x,y,(data->max));

			// Set the pixel in the bitmap.
			setPixelCOLOR((data->img),i,j,iteration_to_color(iters, (data->max)));
		}
	}
	return NULL;
} 

/*
typedef struct {
	double xstart;
	double xend;
	//Zero can be used for ymin. Each thread will generate bottom up in a specified x range.
	double ymax;
	imgRawImage* img;
	double xmin;
	double xmax;
	double ymin; 
	double ymax; 
	int max;
} sectorData;
 */