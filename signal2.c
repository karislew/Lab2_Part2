/* hello_signal.c */
/*
*handler prints "hello world!" and schedules the next alarm
*the main loop detects when the handler has run and prints a message
*
*/
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>
#include <unistd.h>

//sig_atomic_t is used because it is safe to modify inside a signal handler
//handler sets this flag when SIGALARM is delivered
volatile sig_atomic_t handler_called = 0;
void handler(int signum)
{ //signal handler
  printf("Hello World!\n");
  //indicate to main() that the handler has executed
  handler_called = 1;
  //rescheduling the alarm
  alarm(5);
  //exit(1); //exit after printing
}

int main(int argc, char * argv[])
{
  //register handler() to be called when SIGALRM is recieved
  signal(SIGALRM,handler); //register handler to handle SIGALRM
  
  alarm(5); //Schedule a SIGALRM for 5 seconds
  //busy wait for signal to be delivered{
  while(1) {
    //when the signal handler sets the flag, respond in main()
    if(handler_called){
      printf("Turning was right!\n");
      //reset flag and continue waiting for the next alarm
      handler_called = 0;
    }
  }
  return 0; //never reached
}
