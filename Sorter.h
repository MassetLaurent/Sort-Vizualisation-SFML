#ifndef SORTER
#define SORTER

#include <SFML/Graphics.hpp>
#include <SFML/Audio.hpp>
#include <vector>

enum ActionType {
	SWAP,
	COMPARE,
	FINISH,
	SET
};

struct Action {
	int pos1;
	int pos2;
	ActionType actionType;
};

struct Sounds {
	sf::Sound swap;
	sf::Sound compare;
};


class Sorter : public sf::Drawable
{
private:
	std::vector<int>numbers;
	std::vector<Action> actions;
	std::vector<Action> finishActions;
	sf::VertexArray numbersVertices;
	sf::Vector2f windowSize;
	Sounds& sounds;
	
	
	float columnWidth;
	float columnHeight;
	float xOffset;
	float yOffset;
	float nextActionCooldown = 0.05f;

	int currentAction = 0;
	int clearAction = 0;
	int finishAction = 0;
	bool finished = false;
	int comparisons = 0;
	int swaps = 0;

	void swap(int a, int b);
	float valueToYpos(float value);
	int partition(int l, int h);
	void merge(int l, int m, int r);

	//override Drawabble draw method
	void draw(sf::RenderTarget& target, sf::RenderStates states) const override;

public:
	Sorter(unsigned int size, sf::Vector2f windowSize, Sounds& sounds);

	void randomize();
	void resetVertices();

	void restart();
	void update(float dt);
	inline int getComparisons() { return comparisons; }
	inline int getSwaps() {return swaps;}

	void bubbleSort();
	void selectionSort();
	void insertionSort();
	void mergeSort(int l, int r);
	void quickSort(int l, int r);

};
#endif
