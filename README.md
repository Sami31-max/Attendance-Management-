# Attendance-Management System
The Attendance Management System is a console-based application developed in the C programming language. It is designed to help maintain basic student records and manage attendance using file handling techniques. The program uses a structure to store each student’s ID, name, and attendance status, and it saves all information in a binary file so that the data remains available even after the program is closed.

The system provides several core features, including adding new students, deleting existing students, updating student names, marking attendance, viewing all attendance records, and saving a daily attendance report as a text file. These features make the program more practical and closer to real-life attendance systems.

To store data, the program uses a binary file named Attendance.dat, where each student record is written or updated using fwrite() and fseek(). Deleting a student is done safely by creating a temporary file, copying all records except the one to delete, and then replacing the original file. Attendance is marked by searching for a student using their ID and updating their status (P for Present, A for Absent). The daily report feature allows the user to save all student records in a separate text file named with the current date (for example, “2025-02-01.txt”).

The program is designed using a modular approach, with separate functions for each operation. This improves readability, maintainability, and allows easy future expansion, such as adding login systems, subject-wise attendance, or monthly statistics.

Overall, this project demonstrates the use of structures, file handling, loops, conditions, and modular programming in C. It is a simple, efficient, and practical application suitable for learning and demonstrating advanced C programming concepts.
