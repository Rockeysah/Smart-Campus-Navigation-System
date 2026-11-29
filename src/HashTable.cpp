// Purpose: Implements a custom string hash table using separate chaining.
// Author: Sushil Tiwari
#include "HashTable.h"
#include <cctype>
#include <iostream>
// Change all letter in a string to uppercase.
static std::string upperText(const std::string& s) {
std::string result = s;  
// It is loop to go through each character in string.
for (char& c : result) c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
return result;
}
// Create Hash Table.
HashTable::HashTable(std::size_t capacity) : buckets(capacity ? capacity : 11), entryCount(0), collisionCount(0) {}
// Changes given Text to upppercase.
std::string HashTable::normalize(const std::string& value) const { return upperText(value); }
// Calculate hash value for given key.
std::size_t HashTable::hashFunction(const std::string& key) const {
unsigned long long hash = 0;
for (unsigned char c : key) hash = (hash * 31 + c) % buckets.size();
return static_cast<std::size_t>(hash);
}
// Give a key and record index into hash table.
bool HashTable::insert(const std::string& key, int recordIndex) {
std::string normalized = normalize(key);
std::size_t index = hashFunction(normalized);
// To check whether key already exit or not in hash table.
for (const Entry& entry : buckets[index]) if (entry.key == normalized) return false;
// Count a coollisiom when bucket is not empty.
if (!buckets[index].empty()) ++collisionCount;
// Store key and its record index.
buckets[index].push_back({normalized, recordIndex});
++entryCount;
return true;
}
// Find key and return its record index.
int HashTable::find(const std::string& key) const {
std::string normalized = normalize(key);
std::size_t index = hashFunction(normalized);
// Search through selected buckeet for key and if found return record index.
for (const Entry& entry : buckets[index]) if (entry.key == normalized) return entry.recordIndex;
return -1;
}
// Check if there is key found in hash table.
bool HashTable::contains(const std::string& key) const { return find(key) != -1; }
// Return total number of bucket.
std::size_t HashTable::capacity() const { return buckets.size(); }
// Return total number of entries.
int HashTable::size() const { return entryCount; }
// Return total number of collision in hash table.
int HashTable::collisions() const { return collisionCount; }
// Check whether ID start with F folloed by 3 number digit.
bool HashTable::validID(const std::string& id) {
if (id.size() != 4 || std::toupper(static_cast<unsigned char>(id[0])) != 'F') return false;
return std::isdigit(static_cast<unsigned char>(id[1])) &&
std::isdigit(static_cast<unsigned char>(id[2])) &&
std::isdigit(static_cast<unsigned char>(id[3]));
}

// Create a facility dayabase that store facility informationand ID.
FacilityDatabase::FacilityDatabase() : idTable(11) {}
// Add new facility in database.
bool FacilityDatabase::add(const Facility& facility) {
    // Checking if facility ID match F followed by three number digit format.
if (!HashTable::validID(facility.id)) return false;
int index = static_cast<int>(records.size());
// Insert ID and Record Index tinto Hash Table.
if (!idTable.insert(facility.id, index)) return false;
// Add facility record.
records.push_back(facility);
return true;
}
// Search for facility by its facility id.
const Facility* FacilityDatabase::findByID(const std::string& id) const {
int index = idTable.find(id);
// To check whether index is valid or not.
if (index < 0 || index >= static_cast<int>(records.size())) return nullptr;
return &records[static_cast<std::size_t>(index)];
}
// Display all facility in databse.
void FacilityDatabase::displayAll() const {
if (records.empty()) {
std::cout << "No facilities are available.\n";
return;
}
// Display information about all facility.
for (const Facility& facility : records) {
std::cout << facility.id << " | " << facility.name << " | "
<< facility.building << " | " << facility.category << '\n';
}
std::cout << "Total facilities: " << records.size() << '\n';
}
// Display number facility.
int FacilityDatabase::size() const {
return static_cast<int>(records.size());
}


// Display infromation about hash table capacity. entries and collision.
void FacilityDatabase::printHashStats() const {
    std::cout << "Hash capacity: " << idTable.capacity()
              << ", entries: " << idTable.size()
              << ", collisions: " << idTable.collisions() << '\n';
}

// Seach for facility by name.
void FacilityDatabase::findByName(const std::string& name) const {
    std::string search = upperText(name);
    bool found = false;
// Check each facility by name and compare with another to find match
    for (const Facility& facility : records) {
        if (upperText(facility.name).find(search) != std::string::npos) {
            std::cout << facility.id << " | " << facility.name << " | "
                      << facility.building << " | " << facility.category << '\n';
            found = true;
        }
    }

    if (!found) {
        std::cout << "No facilities found with that name.\n";
    }
}
// Display by Seaching for facilities by catogory.
void FacilityDatabase::findByCategory(const std::string& category) const {
    std::string search = upperText(category);
    bool found = false;
// Check each facility by category and ompare with another to find match
    for (const Facility& facility : records) {
        if (upperText(facility.category).find(search) != std::string::npos) {
            std::cout << facility.id << " | " << facility.name << " | "
                      << facility.building << " | " << facility.category << '\n';
            found = true;
        }
    }

    if (!found) {
        std::cout << "No facilities found in that category.\n";
    }
}
// Display number of facilitity in each catogoty.
void FacilityDatabase::printCategoryReport() const {
    if (records.empty()) {
        std::cout << "No facilities available for category report.\n";
        return;
    }
     // Check each catogery only once.
    for (std::size_t i = 0; i < records.size(); ++i) {
        bool alreadyPrinted = false;
        
        for (std::size_t j = 0; j < i; ++j) {
            if (upperText(records[i].category) == upperText(records[j].category)) {
                alreadyPrinted = true;
                break;
            }
        }
        // Count catogoty that have not been printed yet.
        if (!alreadyPrinted) {
            // To count how many facciloity does this catogory have.
            int count = 0;
            // Check all catogory and compare with current catogory.
            for (const Facility& facility : records) {
                if (upperText(facility.category) == upperText(records[i].category)) {
                    ++count;  // Increase count
                }
            }
             // Display catogory and their number of facilities.
            std::cout << records[i].category << ": " << count << " facilities\n";
        }
    }
}
