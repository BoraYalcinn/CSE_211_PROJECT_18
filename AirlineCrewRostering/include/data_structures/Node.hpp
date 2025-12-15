#include<string>
#include<LinkedList.h>
#include<src/data_structures/LinkedList.cpp>
#define MAX_QUAL 3

#ifndef CSE_211_PROJECT_18_NODE_H
#define CSE_211_PROJECT_18_NODE_H
struct Crew { 
    // Data to be kept
    std::string Role;
    std::string S_Pos;
    std::string Qual[MAX_QUAL]; 
    short Seniority;
    // Data to be kept and processed
    int M_Hour = 0;
    short D_Hour = 0;
    std::string C_Pos;
    // Constructor
    Crew(std::string role, std::string s_pos, std::string qual[], short seniority, std::string c_pos) {
        Role = role;
        S_Pos = s_pos;
        Seniority = seniority;
        C_Pos = c_pos;
        for(int i = 0; i < 3; ++i) {
            Qual[i] = qual[i];
        }
    }
};

struct Flight {
    std::string P_From;
    std::string P_To;
    std::string T_From; 
    std::string T_To;
    std::string Qual;
    Flight(std::string pf, std::string pt, std::string tf, std::string tt, std::string q) 
        : P_From(pf), P_To(pt), T_From(tf), T_To(tt), Qual(q) {}
};

struct Port
{
    LinkedList<Crew> Crew_list;

    Port(LinkedList<Crew>CL):Crew_list(CL){}
};


#endif



