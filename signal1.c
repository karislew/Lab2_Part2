/* hello_signal.c */

/*
*program registers a signal handler for SIGALRM,
*schedules an alarm to occur after 5 seconds
*and busy waits until the handler notifies the main program
*/
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

//sig_atomic_t is used because it is safe to modify inside a signal handler
//handler sets this flag when SIGALARM is delivered
volatile sig_atomic_t handler_called = 0;
//signal handler for SIGALRM 
//prints a message and sets a flag so the main loop knows the signal arrived
void handler(int signum)
{ //signal handler
  printf("Hello World!\n");
  //mark that signal handler has run 
  handler_called = 1;
  //exit(1); //exit after printing
}

int main(int argc, char * argv[])
{
  //register handler to handle SIGALRM
  signal(SIGALRM,handler); 
  
  //Schedule a SIGALRM for 5 seconds
  alarm(5); 
  while(!handler_called); //busy wait for signal to be delivered{
  //prints after the signal handler has executed 
  printf("Turning was right!\n");
  return 0; //never reached
}
