Day 2 - Exercise 16:  Menu-driven embedded sw using do-while loop.

Key difference:
    - "while" checks the condition before executing the loop body. 
    - "do-while" executes the loop body first, then checks the condition. Therefore, it runs at least once. 
    
Your task: Menu-driven embedded system 

Write a program that displays this menu and repeats it until the user enters '0'.

    Expected behavior:
        - Enter '1' -> print "Reading sensor...".
        - Enter '2' -> print "Checking battery...".
        - Enter '0' -> print "Exiting program..." and "stop".
        - Any other number -> print "Invalid option!"
        
Use a "do-while" loop and a "switch-case" statement.