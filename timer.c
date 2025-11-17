//this program demonstrates how to use signals to create a recurring timer
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h> 
#include<time.h> 


volatile sig_atomic_t handler_called = 0; 
volatile sig_atomic_t alarm_count = 0;
//track when the program started so we can measure total run time
time_t start_time; 

//handles SIGALRM 
//prints message, notifies main() that the signal occurred
//increments the total alarm count, schdules the next alarm
void alarm_handler(int signum)
{ 
  printf("Hello World!\n"); 
  handler_called = 1; 
  alarm_count++; 
  alarm(1); 
} 
//handles SIGINT
//when user presses Ctrl-C the program prints numver of alarms processed
//and total time the program was running
void signit_handler(int signum){
  time_t end_time = time(NULL); 
  double elapsed = difftime(end_time,start_time); 
  printf("\nProgram recieved %d alarms\n",alarm_count); 
  printf("Total system time: %.0f seconds\n",elapsed); 
  //ensure output is printed before exiting 
  fflush(stdout); 
  exit(0); 
} 

int main(){ 
  //record the start time for time calculations
  start_time = time(NULL); 
  //recurring every second
  //register handlers
  signal(SIGALRM, alarm_handler);
  //calls the function when Control C is pressed  
  signal(SIGINT, signit_handler); 
  //start first alarm
  alarm(1); 
  //infinite event loop 
  while(1)
  { 
  if(handler_called)
    { 
      printf("Turning was right!\n"); 
      //flush for real-time console behavior
      fflush(stdout); 
      handler_called = 0; 
    } 
  }
  return 0; 
}
