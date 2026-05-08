#include<random>
#include<math.h>
#include "Sorter.h"

//constructor
Sorter::Sorter(unsigned int size, sf::Vector2f windowSize, Sounds& sounds)
	: numbers(size, 0), numbersVertices(sf::PrimitiveType::Triangles, size*6), windowSize(windowSize), sounds(sounds)
{

	columnWidth = windowSize.x /size *0.9;

	for (int i = 0; i < size; i++)
	{
		numbers[i] = i + 1;
		finishActions.push_back({i,i, ActionType::FINISH});
	}
	
	randomize();
	
	xOffset = windowSize.x / 2.f - numbers.size() * columnWidth / 2.f;
	yOffset = windowSize.y / 2.f - 400.f;
	
	resetVertices();
}
 

int random_int(int min, int max)
{
	static thread_local std::mt19937 generator{std::random_device{}()};
	std::uniform_int_distribution<int> distribution(min, max);
	return distribution(generator);
}

void Sorter::swap(int a, int b)
{
	int temp = numbers[a];
	numbers[a] = numbers[b];
	numbers[b] = temp;
}

float Sorter::valueToYpos(float value)
{
	int drawableSize = windowSize.y - yOffset - 30;
	int quant = drawableSize / numbers.size();
		
	return windowSize.y - value * quant - yOffset;
}

int Sorter::partition(int l, int h)
{
	int pivot = numbers[h];
	int i = l - 1;
	for (int j = l; j <= h-1; j++)
	{
		actions.push_back({ j, h, ActionType::COMPARE });
		if (numbers[j] < pivot)
		{
			i++;
			actions.push_back({ i, j, ActionType::SWAP });
			swap(i, j);
		}
	}

	actions.push_back({ i+1, h, ActionType::SWAP });
	swap(i + 1, h);

	return i + 1;
}

void Sorter::merge(int l, int m, int r)
{
	int n1 = m - l + 1;
	int n2 = r - m;
	std::vector<int> L(n1), R(n2);

	for (int i = 0; i < n1; i++)
		L[i] = numbers[l + i];

	for (int j = 0; j < n2; j++)
		R[j] = numbers[m + 1 + j];

	int i = 0, j = 0, k = l;

	while (i < n1 && j < n2 )
	{
		actions.push_back({ l+i, m+1+j, ActionType::COMPARE });
		if (L[i] <= R[j])
		{
			actions.push_back({ k, L[i], ActionType::SET });
			numbers[k] = L[i];
			i++;
		}
		else
		{
			actions.push_back({ k, R[j], ActionType::SET});
			numbers[k] = R[j];
			j++;
		}
		k++;
	}

	while (i < n1)
	{
		actions.push_back({ k, L[i], ActionType::SET });
		numbers[k] = L[i];
		i++;
		k++;
	}

	while (j < n2)
	{
		actions.push_back({ k, R[j], ActionType::SET });
		numbers[k] = R[j];
		j++;
		k++;
	}
}

void Sorter::draw(sf::RenderTarget& target, sf::RenderStates states) const
{
	target.draw(numbersVertices);
}

void Sorter::randomize()
{
	for (int i = 0; i < numbers.size(); i++)
	{
		int randomPoz = random_int(0, numbers.size() - 1);
		swap(i, randomPoz);
	}
}

void Sorter::resetVertices()
{
	for (int i = 0; i < numbers.size(); i++)
	{
		float yPos = valueToYpos(numbers[i]);
		sf::Vector2f topLeft = { columnWidth * i, yPos };
		sf::Vector2f topRight = { columnWidth * (i+1), yPos };
		sf::Vector2f bottomLeft = { columnWidth * i, windowSize.y - yOffset};
		sf::Vector2f bottomRight = { columnWidth * (i +1), windowSize.y - yOffset};

		topLeft += {xOffset, 0.f};
		topRight += {xOffset, 0.f};
		bottomLeft += {xOffset, 0.f};
		bottomRight += {xOffset, 0.f};

		//first triangle
		numbersVertices[i * 6 + 0].position = topLeft;
		numbersVertices[i * 6 + 1].position = topRight;
		numbersVertices[i * 6 + 2].position = bottomRight;
		
		//second triangle
		numbersVertices[i * 6 + 3].position = topLeft;
		numbersVertices[i * 6 + 4].position = bottomLeft;
		numbersVertices[i * 6 + 5].position = bottomRight;

		for (int j = 0; j < 6; j++)
			numbersVertices[i * 6 + j].color = sf::Color::White;
	}
}

void Sorter::restart()
{
	currentAction = 0;
	clearAction = 0;
	finishAction = 0;
	finished = false;
	comparisons = 0;
	swaps = 0;
	actions.clear();
	randomize();
	resetVertices();
}

void Sorter::update(float dt)
{
	nextActionCooldown -= dt;
	if (nextActionCooldown > 0.f) return;

	nextActionCooldown = 0.05f;
	if (finished && finishAction < finishActions.size())
	{
		int i1 = finishActions[finishAction].pos1;
		int i2 = finishActions[finishAction].pos2;
		for (int i = 0; i < 6; i++)
		{
			numbersVertices[i1 * 6 + i].color = sf::Color::Cyan;
			numbersVertices[i2 * 6 + i].color = sf::Color::Cyan;
			sounds.compare.play();
		}
		finishAction++;
	}

	if (currentAction > 10 && clearAction < actions.size())
	{
		int i1 = actions[clearAction].pos1;
		int i2 = actions[clearAction].pos2;

		for (int i = 0; i < 6; i++)
		{
			numbersVertices[i1 * 6 + i].color = sf::Color::White;
			if (actions[clearAction].actionType != ActionType::SET)
				numbersVertices[i2 * 6 + i].color = sf::Color::White;
		}
		clearAction++;
	}

	if (clearAction >= actions.size()) finished = true;


	if (currentAction >= actions.size()) return;

	int i1 = actions[currentAction].pos1;
	int i2 = actions[currentAction].pos2;

	switch (actions[currentAction].actionType)
	{
	case ActionType::COMPARE:
		for (int i = 0; i < 6; i++)
		{
			numbersVertices[i1 * 6 + i].color = sf::Color::Yellow;
			numbersVertices[i2 * 6 + i].color = sf::Color::Yellow;
			sounds.compare.play();
		}
		comparisons++;
		break;
	case ActionType::SWAP:
		for (int i = 0; i < 6; i++)
		{
			float tempY = numbersVertices[i1 * 6 + i].position.y;
			numbersVertices[i1 * 6 + i].position.y = numbersVertices[i2 * 6 + i].position.y;
			numbersVertices[i2 * 6 + i].position.y = tempY;
			numbersVertices[i1 * 6 + i].color = sf::Color(0, 200, 0);
			numbersVertices[i2 * 6 + i].color = sf::Color(0, 200, 0);
		}
		sounds.swap.play();
		swaps++;
		break;

	case ActionType::SET:
	{
		float yPos = valueToYpos(i2);
		numbersVertices[i1 * 6 + 0].position.y = yPos;
		numbersVertices[i1 * 6 + 1].position.y = yPos;
		numbersVertices[i1 * 6 + 3].position.y = yPos;
		for (int i = 0; i < 6; i++) numbersVertices[i1 * 6 + i].color = sf::Color(0,200,0);
		sounds.swap.play();
		swaps++;
		break;
	}

	default:
		break;
	}
	currentAction++;
}


//Sort algorithms
void Sorter::bubbleSort()
{
	for (int i = 0; i < numbers.size() -1; i++)
	{
		for (int j = 0; j < numbers.size() - i - 1; j++)
		{
			actions.push_back({j,j+1, ActionType::COMPARE});
			if (numbers[j] > numbers[j+1])
			{
				actions.push_back({ j,j + 1, ActionType::SWAP});
				swap(j, j+1);
			}
		}
	}
}

void Sorter::selectionSort()
{
	for (int i = 0; i < numbers.size() ; i++)
	{
		int min = i;
		for (int j = i + 1; j < numbers.size() ; j++)
		{
			actions.push_back({ j, min, ActionType::COMPARE });
			if (numbers[j] < numbers[min])
				min = j;
		}
		actions.push_back({ i, min, ActionType::SWAP });
		swap(i, min);
	}
}

void Sorter::insertionSort()
{
	for (int i = 0; i < numbers.size(); i++)
	{
		for (int j = i; j > 0; j--)
		{
			actions.push_back({ j, j - 1, ActionType::COMPARE });
			if (numbers[j] < numbers[j - 1])
			{
				actions.push_back({ j, j - 1, ActionType::SWAP });
				swap(j, j - 1);
			}
			else break;
		}
	}
}

void Sorter::mergeSort(int l, int r)
{
	if (l >= r) 
		return;
	int mid = l + (r - l) / 2;
	mergeSort(l, mid);
	mergeSort(mid + 1, r);
	merge(l, mid, r);
}

void Sorter::quickSort(int l, int r)
{
	if (l >= r) return;

	int pi = partition(l, r);
	quickSort(l, pi - 1);
	quickSort(pi + 1, r);
}
