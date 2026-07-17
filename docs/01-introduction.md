# 1. Introduction

> Chapter 1 of the MHB4448 final report, *Design and Development of Warehouse Robot*.

The field of autonomous robots is expanding quickly on a global scale, both in the variety of new applications it is seeing and in the interest it is receiving from established players in the automobile, truck, public transportation, industrial and military sectors. Autonomous robotic systems carry the potential for significant improvements in operational effectiveness and safety.

The need to produce quicker, more affordable and sustainable last-mile delivery is increasing as a result of the explosive expansion of e-commerce. Autonomous robots can resolve several problems at once: decreased capacity, driver shortages, damaged and stolen goods, unsuccessful deliveries and increased traffic congestion.

An autonomous robot is one developed and manufactured to function for lengthy periods without human assistance. Beyond performing its delivery mission correctly, it must take into account the numerous situations that may arise and behave accordingly. Even under challenging circumstances it must act quickly while considering the safety of nearby pedestrians. Autonomous robots are designed to operate alongside people and to make their lives easier.

Numerous robots are already in use worldwide across industry, homes, military applications and disaster management. Robotics has improved human life in many ways and offers a safer, more effective alternative to labour-intensive or difficult jobs. Robots that move freely across a physical environment without human guidance include cleaning robots like the Roomba, delivery robots and autonomous vehicles.

To be considered **fully autonomous**, a robot must be completely aware of its surroundings and capable of acting on inputs from its various system modules. It must:

1. Gather data from sensors
2. Comprehend its surroundings
3. Localise itself precisely in space
4. Devise the best strategy to accomplish its objective

To actually move the system in the real environment, the instructions obtained from these modules must be combined by the robot in real time and provided to a control node.

---

## 1.1 Study on Existing System

<div align="center">
<img src="figures/fig-1.1-existing-vision-based-system.jpg" alt="Existing vision based system" width="620">

*Fig. 1.1 — Existing vision-based system*
</div>

Existing warehouse robots use **computer vision systems** combined with conveyor belts and mechanised arms to identify products and route them to the proper bins and warehouse slots.

---

## 1.2 Proposed System

Our model is built using an **RFID sensor**, which is affordable, and by using it we can assign the robot as many destinations as we need. We also implemented **GPS connectivity** to track the robot's current location, and added **theft detection** so that when the delivery material is lost it is notified on a website running on a webserver hosted by the **ESP8266**.

| | Existing system | This project |
|---|---|---|
| **Identification** | Computer vision | RFID tags (13.56 MHz) |
| **Routing** | Conveyor belts + mechanised arms | Per-tag route, driven by DC motors |
| **Cost** | High | Low — commodity parts |
| **Location awareness** | Fixed infrastructure | GPS, tracked live |
| **Theft detection** | — | Force sensor + buzzer + web alert |
| **Extensibility** | Re-train / re-rig | Add another tag |

---

## 1.3 Objective

Our objective is to build an **autonomous delivery robot with efficient cost**. Specifically:

- Use an **RFID tag reader** to set delivery locations
- Use **ultrasonic sensors** for obstruction detection
- Use a **GPS sensor** to track the robot's location in real time
- Use the **ESP8266** to create a server, so the website we developed appears at a certain IP address — through which we can track the weight of the package and the location of the robot simultaneously
- Use a **force sensor** to monitor the weight of the package, so it can be used to identify when the package is lost

---

## 1.4 Problem Statement

These are a few problems encountered while designing a warehouse robot:

- Accidental redundancy
- Messy warehouse layout
- Bad inventory management
- Poor preparedness for seasonal demands
- Unsatisfactory order management

**How this project addresses them:** by using the ultrasonic sensor we can avoid accidents, and by using the RFID tag reader we can create a proper delivery layout for our model. It can be traced and monitored 24/7 through the webserver, and it automatically alerts us when there is theft detection.

---

## 1.5 Applications of the Warehouse Robot

A wide range of warehouse operations can benefit from the efficiency, accuracy and cost-effectiveness that warehouse robots provide. Among the main uses:

### 1.5.1 Goods Transportation

Warehouse robots equipped with **automated guided vehicle (AGV)** or **autonomous mobile robot (AMR)** capabilities can efficiently transport goods within the warehouse. They can navigate predefined routes, load and unload items from shelves, and transport them to designated locations. This eliminates the need for manual transportation, reducing labour costs and minimising the risk of human error.

### 1.5.2 Order Picking

Warehouse robots are used for order fulfilment by automating the picking process. They can navigate the warehouse, identify and retrieve items from shelves, and assemble them for shipment. By optimising picking routes and reducing human involvement, these robots improve order accuracy, speed up processing time and enable more efficient inventory management.

### 1.5.3 Inventory Management

Inventory management duties can be automated using robots with vision systems or **RFID readers**. To identify and monitor items they can use visual data or RFID tags, and they can update inventory databases in real time and ensure precise stock counts. This increases inventory accuracy, reduces stockouts and facilitates effective replenishment planning.

### 1.5.4 Organization of the Warehouse

By independently moving or rearranging objects, robots can help organise the warehouse. To make the best use of available space and adapt to changing inventory requirements, they can rearrange shelves, bins or pallets. This makes it easier to optimise warehouse capacity, simplify inventory flow and design effective storage layouts.

---

**Next:** [2. Literature Survey →](02-literature-survey.md)
