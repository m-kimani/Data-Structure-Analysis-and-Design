# ABCU Course Planner

In this course, the goal was to create a console program that read data from a CSV file, parsed it for course information, stored the courses in an appropriate data structure, displayed the courses in alphanumerical order, and printed the details of a selected course.

I approached this problem by first analyzing the time and space complexity of different data structures and algorithms using pseudocode. Comparing structures like vectors, hash tables, and binary search trees helped me decide which would be most efficient for storing and retrieving course data. Understanding these trade-offs was important, since the performance of the program directly depends on the underlying data structure.

One roadblock I encountered was handling user input errors. Initially, when the user entered an incorrect option, the program would continuously loop the error message. I overcame this by debugging with breakpoints and researching cin errors. I discovered that I needed to clear the input stream after a failure, which allowed the program to properly recover and only display the error message once.

My work in this project expanded my approach to designing software by deepening my understanding of how data structures influence performance. I now recognize the importance of carefully selecting the right data structure for the problem at hand, as it impacts both efficiency and scalability.

This project also evolved the way I write programs that are maintainable, readable, and adaptable. I learned to better organize my code by grouping related methods and fields together, using comments to clearly separate sections in class files, and writing method-level comments so that descriptions appear when hovering over function definitions. These practices not only improve readability but also make the code easier to maintain and extend in the future.
