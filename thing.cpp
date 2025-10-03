#include <iostream>
#include <stdlib.h>
#include <conio.h>
#include <fstream>
#include <ctime>

void screenReload();
void screenSettings();
void settingsMenu();
void applySettings();

bool cmdsSetting;

int main() {
    std::string userInput;

    //generate "settings.txt" file if one doesnt exist
    std::ifstream settingsFile("settings.txt");
    settingsFile.close();

    while(userInput!="end"){
        screenReload();

        std::cout << "\ninput: ";
        std::cin >> userInput;

        if(userInput=="new"){ //----------------------------------------NEW FILE COMMAND
            std::string fileName;

            //ask for the new file's name
            std::cout << "\nnew file name: ";
            std::cin >> fileName;

            if(fileName != "settings") { //check if the new file isnt replacing the settings.txt file
            std::ofstream generatedFile(fileName+".txt");
            std::cout << "\n(i) file \""<<fileName<<".txt\" has been created";
            std::cout << "\n(i) press any key to continue";
            getch();
            }
            else { //if the name of the file is "settings.txt", return an error message
                std::cout << "\n(!) file name invalid, please try again";
                getch();
            }
        }

        if(userInput=="read"){ //----------------------------------------READ FILE COMMAND
            std::string fileName;

                //ask for which file to read
                std::cout << "\nname of the file: ";
                std::cin >> fileName;

                //check if file name is "settings.txt"
                if(fileName != "settings"){

                //attempt to open the file
                std::ifstream readFile(fileName+".txt");

                //check if file has been opened successfully
                if(readFile.is_open() == true){
                    std::string fileLine;
                    std::string fileContent;

                    //read file and save contents in a variable
                    while(std::getline(readFile,fileLine)){
                        fileContent += fileLine;
                        fileContent.push_back('\n');
                    }

                    //output contents
                    std::cout << "\n"+fileContent+"\n";
                    std::cout << "\n(i) press any key to continue";
                    getch();
                    readFile.close();
                }

                //send error message if file couldnt have been opened
                else{
                    std::cout << "(!) file not found, please try again";
                    getch();
                }
            }
            else{ //if file name is "settings.txt", return an error message
                std::cout << "\n(!) file name invalid, please try again";
                getch();
            }

        }

        if(userInput=="write"){ //----------------------------------------WRITE FILE COMMAND
            std::string fileName;

            //ask for which file to write
            std::cout << "\nname of the file: ";
            std::cin >> fileName;

            if(fileName != "settings"){
                std::fstream writeFile;

                //attempt to open file, check if it has been opened succesfully
                writeFile.open(fileName+".txt");
                if(writeFile.is_open() == true||fileName != "settings"){
                    std::string fileLine;
                    std::string fileContent;
                    std::string textInput;
                    std::string textInput1;
                    std::string textInput2;
                    std::string textFinal;

                    //get current contents of the file
                    while(std::getline(writeFile,fileLine)){
                        fileContent += fileLine;
                        fileContent.push_back('\n');
                    }

                    std::ofstream writeFile(fileName+".txt");
                    std::cout << "\n"+fileContent;
                 std::cout << "\ninput text: ";
                    std::cin >> textInput1;
                    std::getline(std::cin,textInput2);
                    textInput = textInput1 + textInput2;

                    textFinal = fileContent+"\n"+textInput;
                    writeFile << textFinal;

                    std::cout << textFinal;

                    std::cout << "\n(i) text has been written succesfully";
                    std::cout << "\n(i) press any key to continue";
                    getch();
                    writeFile.close();
                }
                else{
                    std::cout << "(!) file not found, please try again";
                    getch();
                }
            }
            else{ //if file name is "settings.txt", return an error message
                std::cout << "\n(!) file name invalid, please try again";
                getch();
            }
        }

        if(userInput=="settings"){ //----------------------------------------SETTINGS COMMAND (full code in function)
                settingsMenu();
            }
    }
    
    //if input is "end", close program
    if (userInput=="end"){ //----------------------------------------END COMMAND
        std::cout << "\n(i) press any key to close";
        getch();
        return 0;
    }
}

//command menu thats like, always there (mostly)
void screenReload() {
    applySettings();
    system("cls");
    std::cout << "--------------------------------------------------\n";
    if(cmdsSetting==true){
        std::cout << "commands:\n";
        std::cout << "- end: closes the program\n";
        std::cout << "- settings: change settings (saves after program is closed)\n";
        std::cout << "- new: creates new .txt file\n";
        std::cout << "- read: outputs contents of a .txt file\n";
        std::cout << "- write: add stuff in the .txt file idk\n";
    }
}

//settings menu screen, replaces screenReload()
void screenSettings() {
    applySettings();
    system("cls");
    std::cout << "--------------------------------------------------\n";
    std::cout << "settings menu:\n";
    std::cout << "- back: go back to the commands menu\n";

    std::cout << "- default: reset back to default settings\n";

    std::cout << "- cmds: toggle the commands help in the commands menu ";
    if(cmdsSetting==true){
        std::cout << "(on)\n";
    }
    else {
        std::cout << "(off)\n";
    }
}

//settings function called by the "settings" command
void settingsMenu() {
    std::string settingsInput;

    while(settingsInput!="back"){
        applySettings();
        screenSettings();

        std::cout << "\ninput: ";
        std::cin >> settingsInput;

        if (settingsInput=="default"){
            std::string defaultPrompt;

            defaultPrompt += "cmds_on\n";

            std::ofstream settingsFile("settings.txt");
            settingsFile << defaultPrompt;
            
            std::cout << "\n(i) settings reset succesfully";
            getch();
        }

        if (settingsInput=="cmds"){
            std::ifstream settingsFile1("settings.txt");
            std::string scroll;
            std::string settings;
            int line = 0;

            while(std::getline(settingsFile1,scroll)){
                if(scroll=="cmds_on"){
                    settings += "cmds_off\n";
                }
                else if (scroll=="cmds_off"){
                    settings += "cmds_on\n";
                }
                else {
                    settings += scroll+'\n';
                }
            }

            settingsFile1.close();

            std::ofstream settingsFile2("settings.txt");
            settingsFile2 << settings;

            std::cout << "\n(i) setting succesfully toggled";
            std::cout << "\n(i) press any key to continue";
            getch();
            settingsFile2.close();
        }
    }
}


void applySettings() {
    std::string line;
    std::ifstream settingsFile("settings.txt");

    while(std::getline(settingsFile,line)){
        if(line=="cmds_on"){
            cmdsSetting = true;
        }
        else if(line=="cmds_off"){
            cmdsSetting = false;
        }
    }
}