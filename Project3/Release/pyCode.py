import re
import string


'''
the first 3 are a part of the code given to me
'''
def printsomething():
    print("Hello from python!")

def PrintMe(v):
    print("You sent me: " + v)
    return 100

def SquareValue(v):
    return v * v

#end starting code

#function to create list consisiting only of each item once
def uniqueItemList():
    fileContents = open("itemList.txt", "r").read().splitlines()
    itemList = []
    for i in fileContents:
        if(i not in itemList):
            itemList.append(i)
    return itemList

#function returns the number of occurences of each unique item in a 2d array
def qtyList():
    #opens file for use
    fileContents = open("itemList.txt", "r").read().splitlines()
    
    #create item list as an array
    itemList = uniqueItemList()
    #list to be returned
    retList = []
    #for loop iterates through unique item list and generates a count for each item
    for l in itemList:
        count = 0
        for i in fileContents:
            if(l == i):
                count += 1
        #append findings
        retList.append([l, count])

    return retList

#function to print qty lists
def printQtyList():
    #sets list with all qtys of all items to be printed
    itemList = qtyList()
    #iterates and prints all items with qtys
    for i in itemList:
        print("{} was purchased {} times.".format(i[0], i[1]))

#function to return specific element with qty of that element
def numOfEl(elementStr):
    #vars
    itemList = qtyList()
    retVal = 0

    #for loop to find element string and assign qty value to retVal
    for el in itemList:
        if el[0] == elementStr:
            retVal = el[1]
    return retVal;

#function to write the qty list to a file
def writeFreqFile():
    #vars
    myF = open("frequency.dat", "w")
    itemList = qtyList()
    
    #loop to enter data to file
    for el in itemList:
        myF.write("{} {}\n".format(el[0], el[1]))
    myF.close()
