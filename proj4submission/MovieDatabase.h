#ifndef MOVIEDATABASE_INCLUDED
#define MOVIEDATABASE_INCLUDED

#include <string>
#include <vector>

#include <fstream>
#include "treemm.h"

class Movie;

class MovieDatabase
{
  public:
    MovieDatabase();
    ~MovieDatabase();
    bool load(const std::string& filename);
    Movie* get_movie_from_id(const std::string& id) const;
    std::vector<Movie*> get_movies_with_director(const std::string& director) const;
    std::vector<Movie*> get_movies_with_actor(const std::string& actor) const;
    std::vector<Movie*> get_movies_with_genre(const std::string& genre) const;
    
    


  private:
    TreeMultimap <std::string, int> idMap;
    TreeMultimap <std::string, int> directorMap;
    TreeMultimap <std::string, int> actorMap;
    TreeMultimap <std::string, int> genreMap;
    void stringToVector(std::string s, std::vector<std::string>* vect);
    std::vector<Movie*> movies;
    std::string toLower(const std::string s) const{
        if (s.empty())return "";
        std::string nextOne;
       // nextOne+=toupper(s.at(0));
        for(int i=0;i<s.length();i++){
            nextOne+=tolower(s.at(i));
        }
        
        return nextOne;
    }
    
    std::vector<std::vector<std::string>*> toBeDeleted;

    
};

#endif // MOVIEDATABASE_INCLUDED

