// Purpose: Custom separate-chaining hash table for normalized facility IDs.
// Author: Sushil Tiwari
#ifndef HASHTABLE_H
#define HASHTABLE_H
#include <string>
#include <cstddef>
#include <vector>

// Store the information for one campus facility
struct Facility {
std::string id;
std::string name;
std::string building;
std::string category;
};

class HashTable {
private:
struct Entry { std::string key; int recordIndex; };
std::vector<std::vector<Entry>> buckets;
int entryCount;
int collisionCount;
std::string normalize(const std::string& value) const;
std::size_t hashFunction(const std::string& key) const;
public:
// Create Hash Table with given capacity. Default capacity is 11
explicit HashTable(std::size_t capacity = 11);
// Insert a facility ID and its record Index into hash table.
bool insert(const std::string& key, int recordIndex);
// Search for facility ID and return its record index.
int find(const std::string& key) const;
// To check if there is facility id in hash table or not.
bool contains(const std::string& key) const;
// Return total number of bucket in hash table.
std::size_t capacity() const;
// Return total number of entries in hash table.
int size() const;
// Return total number of collision during insertion.
int collisions() const;
static bool validID(const std::string& id);
};

class FacilityDatabase {
private:
// Store facility information in a vector
std::vector<Facility> records;
// Help to find location of facility by ID
HashTable idTable;
public:
// Create empty facility database
FacilityDatabase();
// Add new facility to record vector and its ID to hash table
bool add(const Facility& facility);
// Serch for facility by ID
const Facility* findByID(const std::string& id) const;
// Display all facility recird stored in database.
void displayAll() const;
// Return total number of facility in database.
int size() const;
// Hash table capacity, entries and collision are displayed.
void printHashStats() const;
// Search for facility by name.
void findByName(const std::string& name) const;
// Search for facility by category.
void findByCategory(const std::string& category) const;
// Display how many facilities belongs to each category
void printCategoryReport() const;
};
#endif