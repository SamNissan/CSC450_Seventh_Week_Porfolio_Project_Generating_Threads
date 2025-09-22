// Portfolio_Project_GeneratingThreads.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <thread>       //required library for generating thread
#include <chrono>
#include <windows.h>   //The required header provides declarations for the Windows Application Programming Interface (API)
#include <mutex>      //required library for generating mutual exclusion
#include <iomanip>
using namespace std; 

recursive_mutex resource;     //recursive mutual execlusion will be utilized by each thread

//Count Up Functino
void count_Up_function() {
    resource.lock();         //To lock the mutual exclusion and only allow one thread at a given time to have access to the shared memory (resources) & use the CPU
    cout << "" << endl;
    cout << "Counter Up CPU Thread ID : " << this_thread::get_id() << endl; 
    for (int i = 0; i < 20; ++i) {            //to iterate 20 times for counting up.
        cout << "Counting Up: "<<setw(2) << i+1 <<" in the shared memory address: " << &i << endl;
        this_thread::sleep_for(chrono::milliseconds(15)); //to suspend the execution of counting thread for 15ms after each iteration
    }//End of FOR-LOOP

    resource.unlock();                                          //Unlock the mutex and freeing the CPU and shared resources to allow another thread to use the shared-resources
    this_thread::sleep_for(chrono::microseconds(1));     // wait 1us after unlocking the mutex and freein the CPU
} //End of Count Up Function 

//Count Down Functino
void count_Down_function() {
    resource.lock();         //To lock the mutual exclusion and only allow one thread at a given time to have access to the shared memory (resources) & use the CPU
    cout << "" << endl;
    cout << "Counter Down CPU Thread ID : " << this_thread::get_id() << endl;  
    for (int i = 20; i > -1; --i) {            //to iterate 21 times for counting down up to 0. 
        cout << "Counting Down: "<<setw(2) << i <<" in the shared memory address: " << &i << endl;
        this_thread::sleep_for(chrono::milliseconds(15)); //to suspend the execution of counting thread for 15ms after each iteratino
    }//End of FOR-LOOP

    resource.unlock();                                          //Unlock the mutex and freeing the CPU and shared resources to allow another thread to use the shared-resources
    this_thread::sleep_for(chrono::microseconds(1));     // wait 1us after unlocking the mutex and freein the CPU
} //End of Count Down Function 


int main()
{
    auto start_time = chrono::steady_clock::now();                        //To start counting time

    cout << "Main Process ID          : " << _getpid() << endl;               //To get to know the main process ID
    cout << "Main Process Thread  ID  : " << this_thread::get_id() << endl;  // To get to know the main process thread ID  

    cout << "" << endl;
    thread thread_1(count_Up_function);     //creating first thread.

    cout << "" << endl;
    thread thread_2(count_Down_function);  //creating second thread.

    cout << "" << endl;
    cout << "while thread 1 & 2 are cuncurrently functioning with main thread " << endl;
    resource.lock();
    for (int i = 1; i < 31; ++i) {
        cout << "The Main CPU Thread ID:" << this_thread::get_id() << " is doing something : "<<setw(2) << i <<
            " in the shared memory address: " <<&i<<endl;
        
    } //For-Loop in parent CPU thread
    resource.unlock();
    this_thread::sleep_for(chrono::microseconds(10)); //wait 10us prior to unlocking the resource.
    
     
     cout << "" << endl;
     thread_1.join();         // Wait for thread 1 & 2 to finish execution and return control to main method.
     thread_2.join();

     cout << "" << endl;
     cout << "Counter-Up   Thread_1 has finished." <<endl;   
     cout << "Counter-Down Thread_2 has finished." << endl;   
     cout << "Counters Up & Down threads exiting." << endl;
     cout << "" << endl;

     auto elapsed_time = chrono::duration_cast<chrono::milliseconds>(chrono::steady_clock::now() - start_time).count();  //To count the total elapsed time.
     cout<<"Total elapsed Time in seconds: "<<fixed<<setprecision(2)<< elapsed_time / 1000.0<<endl;
        
     return 0;
} //End of main method 

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

     /*
     The join() method is crucial. It causes the main thread to wait until the respective
     thread (thread_1 or thread_2) finishes its execution before proceeding. This ensures
     that the main thread does not terminate prematurely while other threads are still running.
     */