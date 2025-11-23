#ifndef RECOMMENDER_INCLUDED
#define RECOMMENDER_INCLUDED

#include <string>
#include <vector>

#include <iostream>

class UserDatabase;
class MovieDatabase;

struct MovieAndRank
{
    MovieAndRank(const std::string& id, int score)
     : movie_id(id), compatibility_score(score)
    {}

    std::string movie_id;
    int compatibility_score;
    
};



class Recommender
{
  public:
    Recommender(const UserDatabase& user_database,
                const MovieDatabase& movie_database);
    std::vector<MovieAndRank> recommend_movies(const std::string& user_email,
                                               int movie_count) const;

  private:
    const UserDatabase& userDatabase;
    const MovieDatabase& movieDatabase;
    struct keyData{
        keyData(int s,float r,std::string n,std::string num){
            score=s;
            rating=r;
            name=n;
            idnum=num;
        }
        int score;
        float rating;
        std::string name;
        std::string idnum;
        //return true if first comes before second returns false if first comes after second or order doesn't matter
       
    };
    static bool compare(keyData data1, keyData data2){
        if (data1.score>data2.score){
            return true;
        }else if(data2.score>data1.score){
            return false;
        }
        if (data1.rating>data2.rating){
           // std::cout<<"GOT HERE true"<<std::endl;
            return true;
        }else if (data2.rating>data1.rating){
           // std::cout<<"GOT HERE false"<<std::endl;
            return false;
        }
        if (data1.name<data2.name){
            return true;
        }
        return false;
    }
};

#endif // RECOMMENDER_INCLUDED
