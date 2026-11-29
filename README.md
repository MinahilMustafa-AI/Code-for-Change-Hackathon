# SmartHome: Smart Home Automation System

SmartHome is a smart home control system that lets a user manage the rooms and devices of a house from one place. It was built as an Object-Oriented Programming project and has two versions: a C++ console program that contains the core logic, and a web dashboard that gives the same system a visual, clickable interface.

Live demo: https://minahilmustafa-ai.github.io/Code-for-Change-Hackathon/

## The Problem

In most homes, lights and fans are often left on by mistake, there are many separate switches to control, and elderly people or people with limited mobility find physical switches difficult to use. There is also no single place where a person can see which devices are running at the moment.

## The Solution

SmartHome brings every room and device onto one screen. A user creates an account, logs in, adds rooms such as a bedroom or kitchen, adds devices to each room, and controls them directly. The dashboard shows how many rooms and devices exist and how many of them are currently on.

## Features

A user can sign up and log in with a username and password. After logging in, the user can add or remove rooms and add or remove devices inside each room.

Five types of devices are supported, and each one has its own controls. A light can be turned on or off and its brightness set from 0 to 100 percent. A fan can be turned on or off and its speed set from 1 to 5. An air conditioner can be turned on or off and its temperature set between 16 and 30 degrees Celsius. A fridge can be turned on or off and its internal temperature set between -5 and 10 degrees Celsius. A door lock can be locked or unlocked.

The dashboard shows the total number of rooms, the total number of devices, and how many devices are active or inactive.

## How the C++ Version Works

The C++ version is designed around a base class called device. This is an abstract class, which means it cannot be created on its own. It holds what every device has in common, such as an ID, a name and an on/off status, and it forces every device type to define its own way of showing information and handling custom settings.

The light, fan, AC, fridge and door lock classes all inherit from device. A room stores its devices as pointers to the base class, so one list can hold any type of device, and the correct behaviour is chosen automatically when the program runs. This is runtime polymorphism.

Devices are created with dynamic memory and released when the room is destroyed or when a device is removed. Each device gets a unique ID from a static counter shared by all devices.

The main OOP concepts used in the project are abstraction, inheritance, polymorphism, encapsulation, constructors and destructors, dynamic memory allocation, static members, operator overloading, friend functions and the this pointer. The class diagram is included in the repository as Diagram.drawio.png.

## Technologies Used

The core logic is written in C++. The web dashboard is built with HTML, CSS and JavaScript. The class diagram was drawn using Draw.io.

## How to Run

To use the web dashboard, open the live demo link above, or download the project and open the file index.html in any web browser. No installation is needed.

To run the C++ version, open a terminal in the project folder and compile the code with a C++ compiler such as g++:

    g++ -std=c++11 smart_home_automation.cpp -o smarthome

Then run the program with ./smarthome on Linux or Mac, or smarthome.exe on Windows.

## Project Structure

    smart_home_automation.cpp       C++ console version
    index.html                      Web dashboard
    Diagram.drawio.png              Class diagram
    README.md                       Project description

## Limitations and Future Work

At the moment the data is kept only while the program or page is open, so it resets when the program is closed or the page is refreshed. The devices are simulated and are not connected to real hardware.

Planned improvements include timers and scheduling, energy usage tracking, a security system with motion detection, and saving data permanently.

## Author

Minahil Mustafa
