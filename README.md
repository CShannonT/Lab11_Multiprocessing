# Lab11_Multiprocessing
A small program (mandel) that creates 50 images of increasing zoom on a Mandelbrot plot.
<br>
**Program**
> **mandel** - Creates 50 images of a Mandelbrot plot using multiprocessing. 
> This program has three command line arguments, -c, -t, and -h. Adding -h will 
> cause the program to show its help message and immediately exit. The -c option
> should be followed by a number, which will specify the number of child
> processes used for the creation of the images. The -t argument will have
> each child use the specified number of threads in their image generation.
> <br>
> **Results of Multiprocessing**
> <img width="1653" height="993" alt="Graph - Lab 11" src="https://github.com/user-attachments/assets/e69cf3e0-5e93-4d6e-aa69-2e64a98791ac" />
> The implementation within mandelmovie.c, the main file that governs this program,
> takes in a number of child processes, and will run as many processes as it can in each
> cycle of generation. If the number of children outnumbers the number of images left to be
> created, the number of children is lowered to match the remaining count. The main processes
> waits for all children to finish before creating more.
> <br>
> When running the file with various numbers of children, as seen in the above figure, the
> runtime decreased rapidly from 1 child process to 10 child processes, but the benefits drop
> dramatically as the number of processes increases beyond 10, bottoming off at about 13 to 15
> seconds of runtime. These results are consistent with expectations, as my machine only has a 14
> core CPU. A CPU with more available cores would likely perform even better at higher child
> counts, but that cannot be tested now.
> <br>
> **Results of Multithreading**
> <img width="518" height="970" alt="image" src="https://github.com/user-attachments/assets/ddcb3291-e29f-4e28-93d0-1d9cd8388dc2" />
> Higher thread counts often helped to lower creation times, especially at lower child counts. However,
> thread counts above 10 tended to slightly increase the processing time, but not as drastically as child counts
> above the amount of cores for the CPU would. The sweet spot, in my testing, appeared to be at 5 threads with 15 child processes.
> This value makes sense, as it is a moderate thread count at a child count right around the limit of my CPU's 14 cores.
> <br>
> Be sure to check out the movie made from my 50 images, **mandel.mpg**! It can be found
> in the repo with the rest of the files.
