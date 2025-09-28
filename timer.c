#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h> 
#include<time.h> 


volatile sig_atomic_t handler_called = 0; 
volatile sig_atomic_t alarm_count = 0;

time_t start_time; 

void alarm_handler(int signum)
{ 
  printf("Hello World!\n"); 
  handler_called = 1; 
  alarm_count++; 
  alarm(1); 
} 

void signit_handler(int signum){
  time_t end_time = time(NULL); 
  double elapsed = difftime(end_time,start_time); 
  printf("\nProgram recieved %d alarms\n",alarm_count); 
  printf("Total system time: %.0f seconds\n",elapsed); 
  fflush(stdout); 
  exit(0); 
} 

int main(){ 
  start_time = time(NULL); 
  //recurring every second
  signal(SIGALRM, alarm_handler);
  //calls the function when Control C is pressed  
  signal(SIGINT, signit_handler); 
  alarm(1); 
  while(1)
  { 
  if(handler_called)
    { 
      printf("Turning was right!\n"); 
      fflush(stdout); 
      handler_called = 0; 
    } 
  }
  return 0; 
}
