#include <iostream>
#include <map>
#include <random>
using namespace std; 

class Song{
    string name;
    string artist;
    string path;
    string audio; // to simulate song
public:
    Song(string name, string artist, string path, string audio){
        this->name=name;
        this->artist=artist;
        this->path=path;
        this->audio=audio;
    }
    string getSongName(){
        return name;
    }
    string getAudio(){
        return audio;
    }
    // getters and setters
};

class Playlist{
    string playlistname;
    vector<Song*> songs;
public:
    Playlist(string playlistname){
        this->playlistname=playlistname;
    }

    bool addSong(Song* newSong){
        for(auto song : songs){
            if(newSong==song){
                cout<<"Song already present in playlist!\n";
                return false;
            }
        }
        this->songs.push_back(newSong);
        cout<<"Song added to playlist!\n";
        return true;
    }

    bool removeSong(Song* songToRemove){
        bool isSongPresent=false;
        for(auto song : songs){
            if(song==songToRemove){
                isSongPresent=true;
                break;
            }
        }
        if(!isSongPresent){
            cout<<"Invalid Song, not found in the playlist!\n";
            return false;
        }
        return true;
    }

    bool emptyPlaylist(){
        songs.clear();
        return true;
    }

    vector<Song*> getSongsInPlaylist(){
        return songs;
    }
};

// singleton class as it is manager class
class PlaylistManager{
    static PlaylistManager* instance;
    // playlistname -> playlist
    map<string, Playlist*> playlists;
    PlaylistManager(){
    }
public:
    static PlaylistManager* getPlaylistManager(){
        if(instance==nullptr){
            instance= new PlaylistManager();
        }
        return instance;
    }

    bool createPlaylist(string name){
        if(playlists.count(name)){
            cout<<"Playlist with name " + name + " already exists!\n";
            cout<<"Please try another unique name\n";
            return false;
        }
        Playlist* playlist = new Playlist(name);
        playlists[name]=playlist;
        return true;
    }

    bool addSongToPlaylist(string name, Song* song){
        if(!playlists.count(name)){
            return false;
        }
        playlists[name]->addSong(song);
        return true;
    }

    bool removeSongFromPlaylist(string name, Song* song){
        if(!playlists.count(name)){
            return false;
        }
        playlists[name]->removeSong(song);
        return true;
    }
};

PlaylistManager* PlaylistManager::instance = nullptr;

// abstract strategy class
class PlayingStrategy{
protected:
    Playlist* playlist;
    vector<Song*> sequenceOfSongs;
    int currentSongPtr;
    int numSongsInPlaylist;
public:
    void setPlaylist(Playlist* playlist){
        this->playlist=playlist;
        this->sequenceOfSongs=getSequenceOfSongs();
        currentSongPtr=0;
        numSongsInPlaylist=sequenceOfSongs.size();
    }
    virtual vector<Song*> getSequenceOfSongs() = 0;
    Song* next(){
        currentSongPtr = (currentSongPtr+1) % numSongsInPlaylist;
        return sequenceOfSongs[currentSongPtr];
    }

    Song* previous(){
        currentSongPtr = (currentSongPtr-1) % numSongsInPlaylist;
        return sequenceOfSongs[currentSongPtr];
    }
    // used for custom playing algorithm (overrides this method)
    bool setNextSong(){
        return true;
    }
};

class SequentialPlaying: public PlayingStrategy{
public:
    vector<Song*> getSequenceOfSongs() override{
        return playlist->getSongsInPlaylist();
    } 
};

class RandomPlaying: public PlayingStrategy{
public:
    vector<Song*> getSequenceOfSongs() override{
        vector<Song*> songs(numSongsInPlaylist);
        vector<Song*> songsInPlaylist = playlist->getSongsInPlaylist();
        vector<int> randomPermutation(numSongsInPlaylist);
        iota(randomPermutation.begin(),randomPermutation.end(),0);
        // Random shuffle using a random device and mt19937 engine
        random_device rd;
        mt19937 g(rd());
        shuffle(randomPermutation.begin(),randomPermutation.end(),g);
        for(int i=0;i<numSongsInPlaylist;i++){
            songs[i] = songsInPlaylist[randomPermutation[i]];
        }
        return songs;
    }
};

class CustomPlaying: public PlayingStrategy{
public:
    bool setNextSong(Song* song){
        this->sequenceOfSongs.push_back(song);
        return true;
    }
     vector<Song*> getSequenceOfSongs() override{
        return sequenceOfSongs;
    }
};

int main(){
    return 0;
}