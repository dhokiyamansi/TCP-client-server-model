# Socket Programming in C – Client-Server Communication

This project demonstrates a basic implementation of **socket programming in C**, where a server and a client communicate with each other over a network using the **TCP protocol**.

---

## 1. Overview

* The **server** listens for incoming connections.
* The **client** connects to the server.
* Communication is established using **TCP (Transmission Control Protocol)**.
* Both programs exchange messages interactively once connected.

---

## 2. Networking Context 

This project operates within the **TCP/IP networking model**, and it is important to understand where each component fits:

### Layers Involved

| Layer                 | Role in This Project                                     |
| --------------------- | -------------------------------------------------------- |
| **Application Layer** | Your `server.c` and `client.c` programs run here         |
| **Transport Layer**   | Uses **TCP** for reliable communication                  |

---

## 3. Prerequisites

Before running the project, ensure you have:

* GCC compiler installed (`gcc`)
* A Unix/Linux-based system (or Windows with WSL / MinGW)
* Basic knowledge of terminal usage

---

## 4.How to Run



#### 1. Start the Server

Open a terminal and run:

```bash id="srv123"
gcc server.c -o server
./server
```



#### 2. Start the Client

Open a **second terminal** and run:

```bash id="cli456"
gcc client.c -o client
./client
```



#### 3. Begin Communication

* Once both programs are running, the client and server will connect.
* You can now **start sending messages** between them.

---

## 5.Important Notes

* Always **start the server before the client**.
* Ensure both programs use the same **port number**.
* If running on different machines, update the **IP address** in the client code.

---



## 6. References

The following resources were used for understanding and implementing this project:

* https://www.geeksforgeeks.org/computer-networks/socket-in-computer-network/
* https://www.geeksforgeeks.org/c/socket-programming-cc/
* https://www.cs.rpi.edu/~moorthy/Courses/os98/Pgms/socket.html

