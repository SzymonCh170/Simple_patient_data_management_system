#include <iostream>
#include <windows.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>
#include <stdlib.h>
#include <cstring>  //strcpy
#include <thread>   //sleep
#include <chrono>   //timing
#include <cstdlib>  //rand() and srand()
#include <ctime>    //time()
#include <vector>
#include <cstring>
#include <algorithm>
using namespace std;



struct PatientInfo
{
    char ID[11];
    char Name[25];
    int Age;
    char Sex[7];
    char Phone[15];
    char InjuryDesc[45];
    char Location[20];
    float BodyTemp;
    float HeartRate;
    float ICP ;//intracranial pressure
    float SpO2; //Oxygen saturation
    int Condition;

};



vector<PatientInfo> Patients;
int i,j;
int TotalPatients = 0;
char ID[11];



bool IsRunning = true;
void Menu();
void AddNewPatient();
void ShowAllPatients();
void ShowVitals();
int  SearchPatient(char ID[11]);
void EditPatient(int PatientFoundIndex);
int  AlreadyExists(char GivenLine[30],char InfoType, char ID[11]);
void GoBackOrExit();
void ExitProject();
void UpdateVitals();





void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}



float generateRandomFloat(float low, float high) {
    return low + static_cast<float>(rand()) / (static_cast<float>(RAND_MAX / (high - low)));
}

int generateRandomInt(int low, int high) {
    return low + rand() % (high - low + 1);
}

int main()
{


    while(IsRunning)
    {
        Menu();
        int Option;
        scanf("%d",&Option);
        switch(Option)
        {
        case 0:
            IsRunning = false;
            ExitProject();
            break;
        case 1:
            system("cls");
            printf("\n\t\t Add A New Patient \n\n");
            AddNewPatient();
            GoBackOrExit();
            break;
        case 2:
            system("cls");
            printf("\n\t\t Display Patient List \n\n");
            ShowAllPatients();
            GoBackOrExit();
            break;

        case 3:{
            system("cls");
            printf("\n\t\t Display Vitals \n\n");
            ShowVitals();
            int m = 0;
            while (m<6) {
        UpdateVitals();
        ShowVitals();
        this_thread::sleep_for(chrono::seconds(6));
        m++;
    }
     GoBackOrExit();

            break;
        }
        case 4:
            {
            system("cls");
            printf("\n\t\t **** Search Patient ****\n\n");
            printf(" Enter ID: ");
            scanf("%s",ID);
            int IsFound = SearchPatient(ID);
            if(IsFound<0)
            {
                printf(" Patient Not Found\n\n");
            }
            printf("\n");
            GoBackOrExit();
            break;
            }
        case 5:
{


            system("cls");
            printf("\n\t\t **** Edit Patient Data ****\n\n");
            printf(" Enter ID: ");
            scanf("%s",ID);
            int PatientFoundIndex = SearchPatient(ID);

            if(PatientFoundIndex>=0)
            {
                EditPatient(PatientFoundIndex);
            }
            else
            {
                printf(" No Patient Found\n\n");
            }
            GoBackOrExit();
            break;
}



        default:
            ExitProject();
            break;

        }
    }

    return 0;

}

void Menu()
{
    printf("\n\n\t**Patient Supervision System**\n\n");
    printf("\t\t\tMAIN MENU\n");
    printf("\t\t------------------------\n");
    printf("\t\t[1] Add a new Patient.\n");
    printf("\t\t[2] Display Patient List.\n");
    printf("\t\t[3] Display Vitals.\n");
    printf("\t\t[4] Search Patient.\n");
    printf("\t\t[5] Edit Patient Data.\n");
    printf("\t\t[0] Exit the Program.\n");
    printf("\t\t-----------------------\n");
    printf("\t\tEnter The Choice: ");
}






void AddNewPatient()
{
    char ID[11];
    char Name[25];
    int Age;
    char Sex[6];
    char Phone[15];
    char InjuryDesc[45];
    char Location[20];
    float BodyTemp;
    float HeartRate;
    float ICP ;//intracranial pressure
    float SpO2; //Oxygen saturation
    int Condition;

    int IsValidID = 0;
    while (!IsValidID) {
        printf(" Enter The ID: ");
        scanf("%s", ID);
        clearInputBuffer();
        if (AlreadyExists(ID, 'i', ID) > 0) {
            printf(" Error: This ID is taken.\n\n");
        } else if (strlen(ID) >= 10) {
            printf(" Error: ID exceeds 10 character limit.\n\n");
        } else if (strlen(ID) <= 0) {
            printf(" Error: ID can not be empty.\n\n");
        } else {
            IsValidID = 1;
        }
    }

    int IsValidName = 0;
    while (!IsValidName) {
        printf(" Enter The Name: ");
        scanf(" %[^\n]", Name);
        clearInputBuffer();
        if (strlen(Name) > 24) {
            printf(" Error: Name can not be more than 25 characters.\n\n");
        } else if (strlen(Name) <= 0) {
            printf(" Error: Name can not be empty.\n\n");
        } else {
            IsValidName = 1;
        }
    }

    int IsValidAge = 0;
    while (!IsValidAge) {
        printf(" Enter Patient's Age: ");
        scanf("%d", &Age);
        clearInputBuffer();
        if (Age < 1 || Age > 132) {
            printf("Please select value between 1 to 132 for Patient's Age.\n\n");
        } else {
            IsValidAge = 1;
        }
    }

    int IsValidSex = 0;
    while (!IsValidSex) {
        printf(" Enter Patient's Sex: ");
        scanf("%s", Sex);
        clearInputBuffer();
        if (strcmp(Sex, "Female") != 0 && strcmp(Sex, "Male") != 0) {
            printf("Please select either Female or Male for Patient's Sex.\n\n");
        } else if (strlen(Sex) <= 0) {
            printf("Sex value cannot be empty.\n\n");
        } else {
            IsValidSex = 1;
        }
    }

    int IsValidPhone = 0;
    while (!IsValidPhone) {
        printf(" Enter The Phone: ");
        scanf("%s", Phone);
        clearInputBuffer();
        if (AlreadyExists(Phone, 'p', ID) > 0) {
            printf(" This Phone Number Already Exists\n");
        } else if (strlen(Phone) > 10) {
            printf(" Error: Phone can not be more than 10 characters.\n\n");
        } else if (strlen(Phone) <= 0) {
            printf(" Error: Phone can not be empty.\n\n");
        } else {
            IsValidPhone = 1;
        }
    }

    int IsValidInjuryDesc = 0;
    while (!IsValidInjuryDesc) {
        printf("Enter Injury Description: ");
        scanf(" %[^\n]s", InjuryDesc);
        clearInputBuffer();
        if (strlen(InjuryDesc) <= 0) {
            printf(" Error: Injury Description cannot be empty.\n\n");
        } else if (strlen(InjuryDesc) >= 40) {
            printf(" Error: Injury Description cannot be longer than 40 characters.\n\n");
        } else {
            IsValidInjuryDesc = 1;
        }
    }


    int IsValidLocation = 0;
    while (!IsValidLocation) {
        printf(" Enter Patient's Location: ");
        scanf("%s", Location);
        clearInputBuffer();
        if (strcmp(Location, "WestWing") != 0 &&
            strcmp(Location, "EastWing") != 0 &&
            strcmp(Location, "CentralHospital") != 0 &&
            strcmp(Location, "SupportUnit") != 0) {
            printf("Please select 'WestWing', 'EastWing', 'CentralHospital' or 'SupportUnit' for Patient's Location.\n\n");
        } else if (strlen(Location) <= 0) {
            printf("Location cannot be empty.\n\n");
        } else {
            IsValidLocation = 1;
        }
    }

    int IsValidBodyTemp = 0;
    while (!IsValidBodyTemp) {
        printf(" Enter Patient's Body Temperature: ");
        scanf("%f", &BodyTemp);
       clearInputBuffer();
        if (BodyTemp < 15 || BodyTemp > 48) {
            printf("The data you entered is either incorrect or the patient is already dead.\n\n");
        } else {
            IsValidBodyTemp = 1;
        }
    }

    int IsValidHeartRate = 0;
    while (!IsValidHeartRate) {
        printf(" Enter Patient's Heart Rate: ");
        scanf("%f", &HeartRate);
       clearInputBuffer();
        if (HeartRate < 10 || HeartRate > 500) {
            printf("The data you entered is either incorrect or the patient is already dead.\n\n");
        } else {
            IsValidHeartRate = 1;
        }
    }

    int IsValidICP = 0;
    while (!IsValidICP) {
        printf(" Enter Patient's Intercranial Pressure: ");
        scanf("%f", &ICP);
        clearInputBuffer();
        if (ICP < 2 || ICP > 120) {
            printf("The data you entered is either incorrect or the patient is already dead.\n\n");
        } else {
            IsValidICP = 1;
        }
    }

    int IsValidSpO2 = 0;
    while (!IsValidSpO2) {
        printf(" Enter Patient's Oxygen saturation: ");
        scanf("%f", &SpO2);
        clearInputBuffer();
        if (SpO2 < 15 || SpO2 > 110) {
            printf("The data you entered is either incorrect or the patient is already dead.\n\n");
        } else {
            IsValidSpO2 = 1;
        }
    }

    if ((BodyTemp >= 36.1 && BodyTemp <= 37.2) &&
        (HeartRate >= 60 && HeartRate <= 100) &&
        (SpO2 >= 95 && SpO2 <= 100) &&
        (ICP >= 7 && ICP <= 15)) {
        Condition = 1;  // Normal
    } else if ((BodyTemp >= 35.0 && BodyTemp < 36.1) || (BodyTemp > 37.2 && BodyTemp <= 38.0) ||
               (HeartRate >= 50 && HeartRate < 60) || (HeartRate > 100 && HeartRate <= 110) ||
               (SpO2 >= 90 && SpO2 < 95) ||
               (ICP >= 15 && ICP <= 20)) {
        Condition = 2;  // Stable
    } else if ((BodyTemp >= 32.0 && BodyTemp < 35.0) || (BodyTemp > 38.0 && BodyTemp <= 40.0) ||
               (HeartRate >= 40 && HeartRate < 50) || (HeartRate > 110 && HeartRate <= 130) ||
               (SpO2 >= 80 && SpO2 < 90) ||
               (ICP >= 20 && ICP <= 40)) {
        Condition = 3;  // Unstable
    } else {
        Condition = 4;  // Critical
    }

    if (Condition == 1){
        cout<<"Patient's vitals are in norm";
    } else if (Condition == 2 ){
    cout<<"Patient is stable.\n";
    } else if (Condition == 3){
    cout<<"Patient is unstable.\n";
    } else {
    cout<<"Patient is in a critical condition.\n";}

    Patients.resize(TotalPatients + 1);
    strcpy(Patients[TotalPatients].ID, ID);
    strcpy(Patients[TotalPatients].Name, Name);
    Patients[TotalPatients].Age = Age;
    strcpy(Patients[TotalPatients].Sex, Sex);
    strcpy(Patients[TotalPatients].Phone, Phone);
    strcpy(Patients[TotalPatients].InjuryDesc, InjuryDesc);
    strcpy(Patients[TotalPatients].Location, Location);
    Patients[TotalPatients].BodyTemp = BodyTemp;
    Patients[TotalPatients].HeartRate = HeartRate;
    Patients[TotalPatients].SpO2 = SpO2;
    Patients[TotalPatients].ICP = ICP;
    Patients[TotalPatients].Condition = Condition;
    TotalPatients++;

    printf("\n Patient Added Successfully.\n\n");




}



void ShowAllPatients()
{
    for(int i = 0; i < TotalPatients; i++)
    {
        printf("|%-11s", Patients[i].ID);
        printf("|%-25s", Patients[i].Name);
        printf("|%-4d", Patients[i].Age);
        printf("|%-7s", Patients[i].Sex);
        printf("|%-20s", Patients[i].Phone);
        printf("|%-45s", Patients[i].InjuryDesc);
        printf("|%-20s|\n", Patients[i].Location);


    }
    printf("\n");

}

void ShowVitals()
{
    for(i=0; i<TotalPatients; i++)
    {
        printf("|");
        printf("%-11s", Patients[i].ID);
        printf("|");
        printf("%-25s",Patients[i].Name);
        printf("|");
        printf("%-17.2f",Patients[i].BodyTemp);
        printf("|");
        printf("%-11.2f",Patients[i].HeartRate);
        printf("|");
        printf("%-8.2f",Patients[i].ICP);
        printf("|");
        printf("%-8.2f",Patients[i].SpO2);
        printf("|\n");
        printf("|----------|--------------------|------------------------------|--------------------|-------------|\n");

    }
    printf("\n");


}


int SearchPatient(char ID[11])
{
    system("cls");
    int PatientFoundIndex = -1;

    int i;
    for(i=0; i<TotalPatients; i++)
    {
        if(strcmp(ID,Patients[i].ID) == 0)
        {
            PatientFoundIndex = i;
            printf("\n PATIENT FOUND: %s\n\n",ID);
            printf(" Patient Information\n");
            printf("-------------------------\n");

            printf(" ID:    %s\n",Patients[i].ID);
            printf(" Name:  %s\n",Patients[i].Name);
            printf(" Age: %d\n",Patients[i].Age);
            printf(" Sex: %s\n",Patients[i].Sex);
            printf(" Phone: %s\n",Patients[i].Phone);
            printf(" Injury Description: %s\n",Patients[i].InjuryDesc);
            printf(" Location: %s\n",Patients[i].Location);
        }
    }

    return PatientFoundIndex;
}


void EditPatient(int PatientFoundIndex)
{
    printf("\n\t\t **** Update Patient Details ****\n\n");
    printf("\n\t\t **** Use in case of updated patient status or mistakes with initial information input ****\n\n");

    char NewName[25];
    int NewAge;
    char NewSex[7];
    char NewPhone[15];
    char NewInjuryDesc[45];
    char NewLocation[20];
    char ID[11];
    strcpy(ID, Patients[PatientFoundIndex].ID);

    int IsValidName = 0;
    while(!IsValidName)
    {
        printf(" Update Name(0 for skip): ");
        scanf(" %[^\n]",&NewName);
        clearInputBuffer();
        if(strlen(NewName) > 24)
        {
            printf(" Error: Name can not be more than 20 characters.\n\n");
            IsValidName = 0;
        }
        else if(strlen(NewName) <= 0)
        {
            printf(" Error: Name can not be empty.\n\n");
            IsValidName = 0;
        }
        else
        {
            IsValidName = 1;
        }
    }

    int IsValidAge = 0;
    while(!IsValidAge)
    {
        printf(" Update Age(0 for skip): ");
        scanf("%d",&NewAge);
        clearInputBuffer();
        if(NewAge > 132 || NewAge < 0)
        {
            printf("Please select value between 1 to 132 for Patient's Age.\n\n");
            IsValidAge = 0;
        }
        else
        {
            IsValidAge = 1;
        }
    }

    int IsValidSex = 0;
    while(!IsValidSex)
    {
        printf(" Update Sex(0 for skip): ");
        scanf("%s",&NewSex);
        clearInputBuffer();
        if(strcmp(NewSex, "Female") != 0 && strcmp(NewSex, "Male") != 0)
        {
            printf("Please select either Female or Male for Patient's Sex.\n\n");
            IsValidSex = 0;
        }
        if (strlen(NewSex) <= 0)
        {
           printf("Sex value cannot be empty.\n\n");
           IsValidSex = 0;
        }

        else
        {
            IsValidSex = 1;
        }
    }

    int IsValidPhone = 0;
    while(!IsValidPhone)
    {
        printf(" Enter The New Phone(0 for skip): ");
        scanf("%s",&NewPhone);
        clearInputBuffer();
        if(strlen(NewPhone) > 20)
        {
            printf(" Error: Phone can not be more than 20 characters.\n\n");
            IsValidPhone = 0;
        }
        else if(strlen(NewPhone) <= 0)
        {
            printf(" Error: Phone can not be empty.\n\n");
            IsValidPhone = 0;
        }
        else if(AlreadyExists(NewPhone,'p',ID) > 0)
        {
            printf(" Error: This Phone Number is Taken.\n\n");
            IsValidPhone = 0;
        }
        else
        {
            IsValidPhone = 1;
        }
    }

    int IsValidInjuryDesc = 0;
    while(!IsValidInjuryDesc)
    {
        printf(" Update Injury Description(0 for skip): ");
        scanf("%s",&NewInjuryDesc);
        clearInputBuffer();
        if(strlen(NewInjuryDesc) > 40)
        {
            printf(" Error: Injury Description can not be more than 40 characters.\n\n");
            IsValidInjuryDesc = 0;
        }
        else if(strlen(NewInjuryDesc) <= 0)
        {
            printf(" Error: Injury Description can not be empty.\n\n");
            IsValidInjuryDesc = 0;
        }
        else
        {
            IsValidInjuryDesc = 1;
        }
    }



    int IsValidLocation = 0;
    while(!IsValidLocation)
    {
        printf(" Update Location(0 for skip): ");
        scanf("%s",&NewLocation);
        clearInputBuffer();
        if(strcmp(NewLocation, "WestWing") != 0 && strcmp(NewLocation,"EastWing") != 0 && strcmp(NewLocation, "CentralHospital") != 0 && strcmp(NewLocation, "SupportUnit") != 0 )
        {
            printf("Please select 'West Wing', 'East Wing', 'Central Hospital' or 'Support Unit' for Patient's location.\n\n");
            IsValidLocation = 0;
        }
        if (strlen(NewLocation) <= 0)
        {
           printf("Location cannot be empty.\n\n");
           IsValidLocation = 0;
        }

        else
        {
            IsValidLocation = 1;
        }
    }



    if(strcmp(NewName,"0") != 0)
    {
        strcpy(Patients[PatientFoundIndex].Name,NewName);
    }

    if(NewAge != 0)
    {
       Patients[PatientFoundIndex].Age = NewAge;
    }

    if(strcmp(NewSex,"0") != 0)
    {
        strcpy(Patients[PatientFoundIndex].Sex,NewSex);
    }

    if(strcmp(NewPhone,"0") != 0)
    {
        strcpy(Patients[PatientFoundIndex].Phone,NewPhone);
    }

    if(strcmp(NewInjuryDesc,"0") != 0)
    {
        strcpy(Patients[PatientFoundIndex].InjuryDesc,NewInjuryDesc);
    }

    if(strcmp(NewLocation,"0") != 0)
    {
        strcpy(Patients[PatientFoundIndex].Location,NewLocation);
    }



    printf(" Patient data update complete.\n\n");

}

int AlreadyExists(char GivenLine[300],char InfoType, char ID[300])
{
    int PhoneExists = 0;
    int IDExists = 0;
    int ep;

    for(ep=0; ep<TotalPatients; ep++)
    {
        if(strcmp(GivenLine,Patients[ep].ID) == 0)
        {
            IDExists++;
        }
        if(strcmp(GivenLine,Patients[ep].Phone) == 0 && strcmp(ID,Patients[ep].ID) != 0)
        {
            PhoneExists++;
        }

    }

    if(InfoType == 'i')
    {
        return IDExists;
    }
    else if(InfoType == 'p')
    {
        return PhoneExists;
    }
    else
    {
        return 0;
    }
}





void GoBackOrExit()
{
    getchar();
    char Option;
    printf(" Go back(b)? or Exit(0)?: ");
    scanf("%c",&Option);
    if(Option == '0')
    {
        ExitProject();
    }
    else
    {
        system("cls");
    }
}



void UpdateVitals() {
    for (int i = 0; i < TotalPatients; i++) {

        if (rand() % 100 < 80) {
            Patients[i].BodyTemp = generateRandomFloat(35.0, 38.0);
        } else {
            Patients[i].BodyTemp = generateRandomFloat(16.0, 45.0);
        }

        if (rand() % 100 < 80) {
            Patients[i].HeartRate = generateRandomInt(60, 110);
        } else {
            Patients[i].HeartRate = generateRandomInt(20, 400);
        }


        if (rand() % 100 < 80) {
            Patients[i].ICP = generateRandomFloat(6.0, 15.0);
        } else {
            Patients[i].ICP = generateRandomFloat(3.0, 110.0);
        }


        if (rand() % 100 < 80) {
            Patients[i].SpO2 = generateRandomFloat(95.0, 100.0);
        } else {
            Patients[i].SpO2 = generateRandomFloat(20.0, 110.0);
        }
    }
}



void ExitProject()
{
    system("cls");
    int i;
    char ThankYou[100]     = " ========= Thank You =========\n";
    char SeeYouSoon[100]   = " ========= Have a nice day! ======\n";
    for(i=0; i<strlen(ThankYou); i++)
    {
        printf("%c",ThankYou[i]);
        Sleep(40);
    }
    for(i=0; i<strlen(SeeYouSoon); i++)
    {
        printf("%c",SeeYouSoon[i]);
        Sleep(40);
    }
    exit(0);
}




