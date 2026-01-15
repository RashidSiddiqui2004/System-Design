#include<iostream>
using namespace std;

// Facade DP is used to separate the external client/ end user from the
// subsystem, consisting of multiple classes interacting with each other.

// Advantages
// 1. Client doesn't need to interact with the different classes
// 2. Client is de-coupled from the system, so in future, if any new class is 
// introduced, end user doesn't need to worry about it.
// 3. Principle of least Knowledge is established. 😍 (Imp. principle)
// This principle states that if a class wants to achieve a functionality,
// it should do it without knowing the internal impl. of other classes,
// just use the arguments to achieve the task.

// Example - public library
// Helpful when clients use our library, they just call the function
// doSomething() and need not to worry about internal implementation.

// Example - Computer bootup process

// How is it different from Adapter DP
// Adapter pattern is used to establish communication between 2 completely
// different classes like audioSystem and bluetoothDevice

// whereas, Facade DP is used to hide a complex subsystem from the external 
// client.

