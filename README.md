# CSC317 Showcase Project: Experimenting with Fracture Modes for Realtime Destruction

For the CSC317 Showcase Project, the aim of this codebase is to implement and showcase fracture modes of any inputted .obj files. 
This project will showcase pre-determined "detonation" event where the object's fragments explode away from the object's center point. If given enough time, an interactive demo will be implemented where a projectile may be shot from the viewer that could break the object upon collision. 

# Paper
The project is based on the paper [Fracture Modes for Realtime Destruction](https://arxiv.org/pdf/2111.05249) by Silvia Sellan and the gang (2022). Using the algorithm described by the paper for calculating fracture modes during pre-computation offline before real-time stimulation, an object can fracture into individual meshes without running a costly crack-propagation algorithm online.   

# Base Code
The project's codebase is based off of [Assignment 5: Meshes](https://github.com/ohnooj/computer-graphics-meshes) with some references from [Assignment 8: Mass-Spring Systems](https://github.com/ohnooj/computer-graphics-mass-spring-systems) for real-time stimulation.

