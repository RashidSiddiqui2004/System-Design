#include <iostream>
#include <ctime>
using namespace std;

class User
{
    static int uidCounter;
    const string uid;
    string name;
    string email;

public:
    User(const string &name,
         const string &email) : uid(to_string(uidCounter++)), name(name), email(email) {}
    string getuid()
    {
        return uid;
    }
    string getName()
    {
        return name;
    }
    string getEmail()
    {
        return email;
    }
};
int User::uidCounter = 0;

class Invitee : public User
{
    bool isAdmin;

public:
    Invitee(const string &name,
            const string &email,
            bool isAdmin) : User(name, email), isAdmin(isAdmin) {}
};

class Meeting
{
    static int idCounter;
    string id;
    string name;
    Invitee *admin;
    int capacity;
    // Participants of the meeting (excluding the Admin)
    vector<Invitee *> invitees;

public:
    time_t starttime;
    time_t endtime;

    Meeting(string &name,
            time_t start,
            time_t end,
            User *admin) : id(to_string(idCounter++)),
                           name(name),
                           starttime(start),
                           endtime(end),
                           capacity(1) // admin
    {
        this->admin = new Invitee(admin->getName(), admin->getEmail(), true);
    }

    const string getId() { return id; }

    const string getName() { return name; }

    bool addInvitee(User *user)
    {
        this->invitees.push_back(new Invitee(user->getName(), user->getEmail(), false));
        this->capacity++;
        return true;
    }

    bool removeInvitee(string uid)
    {
        for (auto it = invitees.begin(); it != invitees.end(); it++)
        {
            if ((*it)->getuid() == uid)
            {
                invitees.erase(it);
                return true;
            }
        }
        cout << "Invitee with given uid " << uid << " not found in selected meeting\n";
        return false;
    }

    void getAllInvitees()
    {
        int inviteeCounter = 0;
        for (auto it = invitees.begin(); it != invitees.end(); it++)
        {
            cout << ++inviteeCounter << ". ";
            cout << (*it)->getName() << " " << (*it)->getEmail() << endl;
        }
    }
};
int Meeting::idCounter = 0;

class MeetingRoomCalender
{
    int numberOfMeetings;
    vector<Meeting *> meetings;

public:
    bool addMeeting(Meeting *meeting)
    {
        meetings.push_back(meeting);
        numberOfMeetings++;
        sort(meetings.begin(), meetings.end());
        cout << "Meeting: " << meeting->getName() << " added successfully.\n";
        return true;
    }

    bool removeMeeting(string meetingId)
    {
        for (auto it = meetings.begin(); it != meetings.end(); it++)
        {
            if ((*it)->getId() == meetingId)
            {
                meetings.erase(it);
                cout << "Meeting with meeting id " + meetingId + "removed..\n";
                return true;
            }
        }
        cout << "Meeting with given meeting id not found for selected meeting room!\n";
        return false;
    }

    // We only need start and end time to check if meeting can be
    // scheduled or not, because meetin room will first verify if the
    // capacity of the meeting room is sufficient or not.
    // then only make this call o/w return false from there only
    bool isMeetingPossible(time_t starttime, time_t endtime)
    {
        for (auto it = meetings.begin(); it != meetings.end(); it++)
        {
            bool condition1ForOverlap = (*it)->starttime >= starttime and (*it)->starttime < endtime;
            bool condition2ForOverlap = (*it)->endtime >= starttime and (*it)->endtime <= endtime;
            if (!(condition1ForOverlap || condition2ForOverlap))
            {
                return true;
            }
        }
        return false;
    };
};

enum MeetingRoomType
{
    SMALL = 2,
    MEDIUM = 4,
    LARGE = 10
};

class MeetingRoom
{
    static int idCounter;
    string id;
    string name;
    int floor;
    char zone;
    MeetingRoomType type;
    MeetingRoomCalender *calender;

public:
    MeetingRoom(string name,
                int floor,
                char zone,
                MeetingRoomType type) : id(to_string(idCounter++)),
                                        name(name),
                                        floor(floor),
                                        zone(zone),
                                        type(type)
    {
        calender = new MeetingRoomCalender();
    }

    string getname()
    {
        return name;
    }

    int getCapacity()
    {
        return this->type;
    }

    string getDescription()
    {
        return (this->name + " " + to_string(this->floor) + " " + this->zone);
    }

    // Determines if the given meeting [start_time, end_time, capacity]
    // is possible in this meeting room.
    bool isMeetingPossible(time_t start_time, time_t end_time, int capacity)
    {
        return this->getCapacity() >= capacity &&
               this->calender->isMeetingPossible(start_time, end_time);
    }

    bool addMeeting(Meeting *meeting)
    {
        return this->calender->addMeeting(meeting);
    }
};
int MeetingRoom::idCounter = 0;

// it should be singleton
// abstract class
class MeetingRoomFactory
{
public:
    virtual MeetingRoom *createMeetingRoom(string name, int floor, char zone) = 0;
};

class SmallMeetingRoomFactory : MeetingRoomFactory
{
public:
    MeetingRoom *createMeetingRoom(string name, int floor, char zone)
    {
        return new MeetingRoom(name, floor, zone, MeetingRoomType::SMALL);
    }
};

class MediumMeetingRoomFactory : MeetingRoomFactory
{
public:
    MeetingRoom *createMeetingRoom(string name, int floor, char zone)
    {
        return new MeetingRoom(name, floor, zone, MeetingRoomType::MEDIUM);
    }
};

class LargeMeetingRoomFactory : MeetingRoomFactory
{
public:
    MeetingRoom *createMeetingRoom(string name, int floor, char zone)
    {
        return new MeetingRoom(name, floor, zone, MeetingRoomType::LARGE);
    }
};

class MeetingRoomManager
{
    static MeetingRoomManager *instance;
    vector<MeetingRoom *> meetingRooms;
    MeetingRoomManager() {}

public:
    static MeetingRoomManager *getInstance()
    {
        if (instance == nullptr)
        {
            instance = new MeetingRoomManager();
        }
        return instance;
    }
    void addMeetingRoom(MeetingRoom *room)
    {
        meetingRooms.push_back(room);
    }
};
MeetingRoomManager *MeetingRoomManager::instance = nullptr;

class MeetingRoomScheduler
{
    MeetingRoomManager *manager;

public:
    bool scheduleMeeting(User *user,
                         time_t startime,
                         time_t endtime,
                         string &name,
                         vector<User *> &invitees)
    {
        int capacity = invitees.size();
        vector<MeetingRoom *> meetingrooms;
        for (auto const &meetingroom : meetingrooms)
        {
            if (meetingroom->isMeetingPossible(startime, endtime, capacity))
            {
                Meeting *meeting = new Meeting(name, startime, endtime, user);
                for (auto i : invitees)
                {
                    meeting->addInvitee(i);
                }
                meetingroom->addMeeting(meeting);
                return true;
            }
        }
        cout << "Can't schedule the meeting. No available room for this slot!!\n";
        return false;
    }
};

// Client
int main()
{
    return 0;
}