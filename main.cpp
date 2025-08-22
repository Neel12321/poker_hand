#include <iostream>
#include <vector>
#include <fstream>
#include <sstream>
#include <string>
#include <ctime>
#include <cstdlib>
#include <unordered_map>
#include <set>

// Class to represent a poker hand
class PokerHand {
public:
    std::vector<std::pair<int, int>> cards; // {Rank, Suit}
    int pokerClass; // Class of the poker hand

    PokerHand(std::vector<std::pair<int, int>> cards, int pokerClass)
        : cards(cards), pokerClass(pokerClass) {}
};

class PokerHandGenerator {
private:
    std::unordered_map<int, int> classOccurrences; // Occurrences of each hand class
    std::unordered_map<std::string, int> handTypeOccurrences; // Occurrences of each hand type

public:
    PokerHandGenerator() {}

    // Generate random poker hands and count occurrences
    void generateHands(int numberOfHands) {
        srand(static_cast<unsigned int>(time(nullptr)));

        std::vector<PokerHand> hands = readDataset();

        for (int i = 0; i < numberOfHands; ++i) {
            int randomIndex = rand() % hands.size();
            classOccurrences[hands[randomIndex].pokerClass]++; // Count occurrences of hand class

            // Classify the hand type
            std::string handType = classifyHandType(hands[randomIndex].cards);
            handTypeOccurrences[handType]++; // Count occurrences of hand type
        }
    }

    // Display the occurrences of each hand class
    void displayClassOccurrences() {
        std::cout << "Occurrences of each hand class:" << std::endl;
        for (const auto& pair : classOccurrences) {
            std::cout << "Class " << pair.first << ": " << pair.second << " occurrences" << std::endl;
        }
    }

    // Display the occurrences of each hand type
    void displayHandTypeOccurrences() {
        std::cout << "Occurrences of each hand type:" << std::endl;
        for (const auto& pair : handTypeOccurrences) {
            std::cout << "Hand Type: " << pair.first << ", Occurrences: " << pair.second << std::endl;
        }
    }

private:
   std::vector<PokerHand> readDataset() {
    std::vector<PokerHand> hands;
    std::ifstream dataset("poker-hand-training-true.csv");

    if (!dataset.is_open()) {
        std::cerr << "Error: Could not open dataset file." << std::endl;
        exit(EXIT_FAILURE);
    }

    std::string line;
    int lineNumber = 1; // Track line number ; We only had to do this because we got too many errors reading the dataset.

    while (std::getline(dataset, line)) {
        if (line.empty()) { // Check for empty line ; We know there isn't one still. 
            continue;
        }

        // Split the line based on commas
        std::istringstream iss(line);
        std::vector<int> tokens;
        int token;
        while (std::getline(iss, line, ',')) { // Use comma as delimiter, since csv file.
            try {
                token = std::stoi(line);
            } catch (const std::invalid_argument& e) {
                std::cerr << "Error: Invalid data on line " << lineNumber << " (expected integer): " << e.what() << std::endl;
                continue;
            }
            tokens.push_back(token);
        }

        // Validate input format (11 integers)
        if (tokens.size() != 11) {
            std::cerr << "Error: Invalid line format on line " << lineNumber << " (expected 11 tokens separated by commas)." << std::endl;
            continue;
        }

        // Create PokerHand object and add it to the hands vector
        std::vector<std::pair<int, int>> cards;
        for (int i = 0; i < 5; ++i) {
            cards.emplace_back(tokens[i * 2 + 1], tokens[i * 2]);
        }
        int pokerClass = tokens[10];
        hands.emplace_back(cards, pokerClass);

        lineNumber++;
    }

    dataset.close();
    return hands;
}




    // Classify the hand type
    std::string classifyHandType(const std::vector<std::pair<int, int>>& cards) {
        if (isRoyalFlush(cards)) {
            return "Royal Flush";
        } else if (isStraightFlush(cards)) {
            return "Straight Flush";
        } else if (isFourOfAKind(cards)) {
            return "Four of a Kind";
        } else if (isFullHouse(cards)) {
            return "Full House";
        } else if (isFlush(cards)) {
            return "Flush";
        } else if (isStraight(cards)) {
            return "Straight";
        } else if (isThreeOfAKind(cards)) {
            return "Three of a Kind";
        } else if (isTwoPair(cards)) {
            return "Two Pair";
        } else if (isPair(cards)) {
            return "Pair";
        } else {
            return "High Card";
        }
    }

    // Helper functions to check hand types
    bool isFlush(const std::vector<std::pair<int, int>>& cards) {
        int suit = cards[0].second;
        for (const auto& card : cards) {
            if (card.second != suit) {
                return false;
            }
        }
        return true;
    }

    bool isStraight(const std::vector<std::pair<int, int>>& cards) {
        std::vector<int> ranks;
        for (const auto& card : cards) {
            ranks.push_back(card.first);
        }
        mergeSort(ranks); // Sort the ranks using merge sort
        for (int i = 1; i < ranks.size(); ++i) {
            if (ranks[i] != ranks[i - 1] + 1) {
                return false;
            }
        }
        return true;
    }

    bool isFullHouse(const std::vector<std::pair<int, int>>& cards) {
        std::unordered_map<int, int> rankCounts;
        for (const auto& card : cards) {
            rankCounts[card.first]++;
        }
        int threeCount = 0;
        int pairCount = 0;
        for (const auto& pair : rankCounts) {
            if (pair.second == 3) {
                threeCount++;
            } else if (pair.second == 2) {
                pairCount++;
            }
        }
        return threeCount == 1 && pairCount == 1;
    }

    bool isFourOfAKind(const std::vector<std::pair<int, int>>& cards) {
        std::unordered_map<int, int> rankCounts;
        for (const auto& card : cards) {
            rankCounts[card.first]++;
        }
        for (const auto& pair : rankCounts) {
            if (pair.second == 4) {
                return true;
            }
        }
        return false;
    }

    bool isThreeOfAKind(const std::vector<std::pair<int, int>>& cards) {
        std::unordered_map<int, int> rankCounts;
        for (const auto& card : cards) {
            rankCounts[card.first]++;
        }
        for (const auto& pair : rankCounts) {
            if (pair.second == 3) {
                return true;
            }
        }
        return false;
    }

    bool isTwoPair(const std::vector<std::pair<int, int>>& cards) {
        std::unordered_map<int, int> rankCounts;
        for (const auto& card : cards) {
            rankCounts[card.first]++;
        }
        int pairCount = 0;
        for (const auto& pair : rankCounts) {
            if (pair.second == 2) {
                pairCount++;
            }
        }
        return pairCount == 2;
    }

    bool isPair(const std::vector<std::pair<int, int>>& cards) {
        std::unordered_map<int, int> rankCounts;
        for (const auto& card : cards) {
            rankCounts[card.first]++;
        }
        for (const auto& pair : rankCounts) {
            if (pair.second == 2) {
                return true;
            }
        }
        return false;
    }

    bool isStraightFlush(const std::vector<std::pair<int, int>>& cards) {
        return isFlush(cards) && isStraight(cards);
    }

    bool isRoyalFlush(const std::vector<std::pair<int, int>>& cards) {
        if (!isFlush(cards)) {
            return false;
        }
        std::vector<int> ranks;
        for (const auto& card : cards) {
            ranks.push_back(card.first);
        }
        mergeSort(ranks); // Sort the ranks using merge sort
        return ranks == std::vector<int>{10, 11, 12, 13, 1}; // Royal Flush: Ace, King, Queen, Jack, Ten
    }

    bool isHighCard(const std::vector<std::pair<int, int>>& hand) {

        // Extract the ranks from the hand
        std::vector<int> ranks;
        for (const auto& card : hand) {
            ranks.push_back(card.first);
        }

        // Check if there are any duplicates (would indicate a pair or higher)
        return std::set<int>(ranks.begin(), ranks.end()).size() == hand.size();
    }

    // Merge sort implementation
    void mergeSort(std::vector<int>& arr) {
        if (arr.size() <= 1) {
            return;
        }
        int mid = arr.size() / 2;
        std::vector<int> left(arr.begin(), arr.begin() + mid);
        std::vector<int> right(arr.begin() + mid, arr.end());
        mergeSort(left);
        mergeSort(right);
        merge(arr, left, right);
    }

    void merge(std::vector<int>& arr, const std::vector<int>& left, const std::vector<int>& right) {
        int leftIdx = 0, rightIdx = 0, idx = 0;
        while (leftIdx < left.size() && rightIdx < right.size()) {
            if (left[leftIdx] <= right[rightIdx]) {
                arr[idx++] = left[leftIdx++];
            } else {
                arr[idx++] = right[rightIdx++];
            }
        }
        while (leftIdx < left.size()) {
            arr[idx++] = left[leftIdx++];
        }
        while (rightIdx < right.size()) {
            arr[idx++] = right[rightIdx++];
        }
    }
};

int main() {
    PokerHandGenerator generator;
    // You can specify the number of hands you want; If the number is less then rarer hands such as flush won't generate only. 
    // This can be further validated in the results. 
    int numberOfHands = 1000;
    generator.generateHands(numberOfHands);
    generator.displayClassOccurrences();
    std::cout << std::endl;
    generator.displayHandTypeOccurrences();

    return 0;
}
