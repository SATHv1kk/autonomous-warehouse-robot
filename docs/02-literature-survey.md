# 2. Literature Survey

> Chapter 2 of the MHB4448 final report, *Design and Development of Warehouse Robot*.

## 2.1 Literature Survey on Previous Papers

### [1] Fully Autonomous Drug and Food Delivery Robot for Hospital and Patient Care Logistic Management based on Artificial Intelligence

**Authors:** Antica Eam opha, Sittikorn Titaviriya, Wibool Piyawattanametha
**Affiliation:** Biomedical Engineering Department, Faculty of King Mongkut's Institute of Technology Ladkrabang

A fully autonomous drug and food delivery robot developed for hospital and patient-care logistic management based on artificial intelligence. The robot acts as an intermediary delivering food, medicine and medical supplies among departments, controlled via intuitive software enabling navigation technology with intelligent coordinate systems — simulating the use area as a map to control the robot's movement.

---

### [2] Autonomous Delivery Robot

**Authors:** Devang Dave, Parth Parsana, Aarjav Ajmera — B.Tech. Students, Department of Electronics and Telecommunication Engineering, SVKM's NMIMS MPSTME, India
**Date:** October 2020

The goal was to build an autonomous delivery robot capable of transporting material to a desired destination. By training and building a model based on the **Keras supervised learning technique** — often referred to as *behavioural cloning* — they achieved an outcome that lets the robot drive on its own based on the operator's driving style and deliver the object as and when required.

---

### [3] Autonomous Robotic Cart for Food Delivery on Airplane

**Author:** Ziyu Wang — MS in Mechatronics and Robotics, Department of Mechanical and Aerospace Engineering, Tandon School of Engineering

A robot cart to deliver food on an airplane autonomously. The article introduces the cart's features, then explains the design of the whole system including circuit connection and programming algorithms. The mechanical components are listed — cart frame, wheel track, scissor screw and food-box lifting structure — followed by the electrical components: microcontroller board, manipulator and stepper motors.

---

### [4] Autonomous Robots in Food Delivery — A Simulation Study

**Author:** Andrea De Capitani Da Vimercate — Politecnico di Milano, School of Management, Economics and Industrial Engineering
**Type:** Dissertation submitted for the Master's degree, Academic year 2018/2019

The technology is studied under the **logistics operations perspective** in the context of the food delivery industry. Operational and economic performance are studied through a simulation study, highlighting the fundamental influential factors affecting the results and underlining the future changes required for more widespread deployment.

---

### [5] Intelligent Goods Carrier Robot

**Authors:** P. Kamal, Upputuri Hari Babu
**Year:** 2021

Design and fabrication of an intelligent load carrier robot for carrying loads in real-world environments — industrial, domestic, hospital and official applications. The environment is allowed to have certain static and dynamic obstacles. The navigation system of *BarBot* has two modes: **learning** and **optimal path planning**.

---

### [6] Literature Review of Mobile Robots for Manufacturing

**Authors:** Michael Shneier, Roger Bostelman — Intelligent Systems Division, Engineering Laboratory
**Reference:** NISTIR 8022, May 2015

Mobile robots are devices that can move autonomously to accomplish their goals. This paper reviews such robots oriented towards manufacturing applications. It describes the kinds of mobile robots used and what criteria are appropriate when deciding to use them. It also covers ways of **localizing** the robots, **controlling** them, and addresses their **safe use** in collaborative applications with humans.

---

### [7] Autonomous Goods Carrier for Household Applications

**Authors:** Prabhakaran S, Barath Krishna G, Yugeshkrishnan M, Vishwa Priya V, Santhoshkumar K, Adhik Namo, Shahid Gaffar — Dept. of Robotics and Automation Engineering, PSG College of Technology, Coimbatore, India
**Published in:** Nat. Volatiles & Essent. Oils, 2021; 8(5): 3008-3019

An autonomous following robot that could carry a minimal load and assist in household purposes. The robot follows the path using **GPS connected to a mobile phone**, providing immediate assistance to people or elderly persons by carrying required materials or equipment.

---

### [8] Design of DeLRo Autonomous Delivery Robot and AI Based Localization

**Author:** Tolga Karakurt — University of South Florida
**Date:** February 26, 2020

Proposes the design and build of a **self-controlled wheeled vehicle** to deliver food. As there are many applications of an autonomous agent for indoor and outdoor environments, this study is conducted on indoor settings, whereas all requirements and design processes are achieved for both operational boundaries.

---

## 2.2 Literature Summary

After reviewing the literature above we understood that the **automation of warehouse operations** — including order picking, inventory control and material handling — has become essential.

Research has concentrated on creating:

- **Collaborative robots**
- **Intelligent pick-and-place systems**
- **Navigation and localization systems**

...in an effort to increase productivity and safety.

Key areas of investigation include:

| Area | Focus |
|---|---|
| **Warehouse layout** | Optimization of physical arrangement |
| **System integration** | Interfacing with management systems |
| **Human-robot interaction** | Safe, productive collaboration |

In order to adapt to changing needs, **scalability, flexibility, safety and dependability** issues are being taken into account. Case studies and actual deployments show the practical advantages of warehouse robotics across numerous businesses, opening the path for more development in this area.

---

**How this project positions against the survey**

The surveyed work leans heavily on vision, behavioural cloning and phone-tethered GPS. This project instead takes the **RFID-routed, dual-microcontroller** approach — trading learned navigation for deterministic, tag-addressed routes — to reach a substantially lower cost point while retaining live GPS tracking and adding theft detection, which none of the surveyed systems provide.

---

**Previous:** [← 1. Introduction](01-introduction.md) · **Next:** [3. Hardware & Software →](03-hardware-and-software.md)
