# SNHU Portfolio
c++ portfolio for SNHU

Project 3 -
This code gives the user 4 options
3 of them use data from itemList.txt and manipulates the data to be expressed in different ways. Including a new file, a histogram, and the specific amount of a certian item.
The last option exits the program.

This project combines C++ and Python, C++ being used as the driver and main computational language while Python is used to manipulate the data.

What it does well -
This code validates input, handles user choice, and performs python computations very well. This code is also well modularized, enabling the reuse of the code in various places.

What could be improved -
This code could be improved through better use of error handling. The code also could use a function to check if a user inputed "item" is in the file, option 2 will tell you if there are zero of an item (that you input), however it must iterate through every line in the .txt before doing so. There may be an easier way that consumes less resources.

What was most difficult - 
While I found the project in general to be fairly easy, the hardest part was displaying the histogram so that it didn't look incredibly jank. I wanted the columns of * to align at the base. Doing this required #include <iomanip> to set width of output during the iteration through the .dat file produced from python's code.
  
Skills learned -
This project helped me learn how to properly integrate these two languages, which will inevitably end up being useful in the future. 
  
How is upkeep -
The code contained in this project is documented using a generous amount of in-line and multi-line comments, enabling anyone who may be unfamiliar with the code to be able to quickly learn and understand the code. The code is also fairly modular, making future edits easier and making the code easier to read in general.
