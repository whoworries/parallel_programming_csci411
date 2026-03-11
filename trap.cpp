/* File:    trap.c
 * Purpose: Calculate definite integral using trapezoidal 
 *          rule.
 *
 * Input:   a, b, n
 * Output:  Estimate of integral from a to b of f(x)
 *          using n trapezoids.
 *
 * Compile: gcc -g -Wall -o trap trap.c
 * Usage:   ./trap
 *
 * Note:    The function f(x) is hardwired.
 *
 * IPP:     Section 3.2.1 (pp. 94 and ff.) and 5.2 (p. 216)
 */


#include <iostream>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include <omp.h>

using namespace std;

// Function Declarations
double f(double x);    /* Function we're integrating */

// START of main function
int main() {
   double  integral = 0.0;   /* Store result in integral   */
   double  a, b;                 /* Left and right endpoints      */
   int     n;                    /* Total number of trapezoids    */
   double  h;                    /* Width of trapezoids       */
   int     thread_count;
   double  start_time, run_time;

   //*************************************************
   // Establish paramaters for the integral function
   //************************************************
   // Request input from user : THREAD COUNT
   cout << "Enter Thread Count : " ;
   cin >> thread_count;
    if (cin.fail())
	{cout << "ERROR: ";
		cout << "   Input error on thread count \n" ;
		return EXIT_FAILURE;
	}
   // Request input from user : ENDPOINTS
   cout << "Enter the left and right enpoints of the integral: ";
   cin >> a >> b;
   if (cin.fail())
	{cout << "ERROR: ";
		cout << "   Input error on left or right endpoints \n" ;
		return EXIT_FAILURE;
	}
 // Request input from user : NUMBER OF TRAPEZOIDAL SECTIONS		
   cout << "Enter the number of trapezoids: " ;
   cin >> n;
   if ((n <=0) or (n % thread_count!= 0) or cin.fail())
   {cout << "ERROR: \n";
	cout << "Number of trapzoids " << n << "   Thread count " <<thread_count 
		 << " division " << n % thread_count << " cin " << cin.fail() << endl;
	cout << "   number of trapezoids must be evenly divisible by the thread count\n"
	     << "   and a number greater than zero \n";
		 return EXIT_FAILURE;
   }

   // grab the first start time
   start_time = omp_get_wtime();
   // Calculate Width of the trapezoid (also known as a step)
   h = (b-a)/n;

   // set the number of threads to run in the program
   omp_set_num_threads(thread_count);

   // begin the parallel section of the program
   #pragma omp parallel
   {
      // define some thread local variables
      int id; 
      double sum = 0.0; double x;
      
      // get threads own id num
      id = omp_get_thread_num();

      // for each thread, we will start at our id num and increment by the number of threads
      for (int i = id; i < n; i = i + thread_count){
         // set out x value to the starting a and increment by which step we are on (multiply step size by i)
         x = a + i * h;
         // calculate triangles area and add it to our threads sum
         sum = sum + (f(x) + f(x + h))/2.0;
      }

      // at the end, each thread will contribute their calculated sum to the total integral
      #pragma omp critical
         integral += sum * h;
      }
   
   // find run time by getting the time and subtracting it from our start time
   run_time = omp_get_wtime() - start_time;

   cout << "With n = " << n << " trapezoids, our estimate of the integral from points "  
        << a << " to " << b << " is " << integral  << endl;
      
   cout << "This was calculated in " << run_time << " seconds" << endl;
  
   return EXIT_SUCCESS;
}  /* main */

/*------------------------------------------------------------------
 * Function:    f
 * Purpose:     Compute value of function to be integrated
 * Input args:  x
 */
double f(double x) {
   double return_val;

   return_val = x*x;
   return return_val;
}  /* f */