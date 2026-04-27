#include <iostream>
#include <vector>
#include <thread>
#include <chrono>


void Summing(std::vector<int>& result, std::vector<int>& v1, std::vector<int> v2, int start, int end);
double VecSum(std::vector<int>& v1, std::vector<int>& v2, int threadsNumber = 1);


int main()
{
	setlocale(LC_ALL, "RU");

	std::vector<int> v1000_1(1000, 5), v1000_2(1000, 87);
	std::vector<int> v10000_1(10000, 8), v10000_2(10000, 397);
	std::vector<int> v100000_1(100000, 74), v100000_2(100000, 545);
	std::vector<int> v1000000_1(1000000, 85), v1000000_2(1000000, 986);

	std::cout << "Количество ядер: " << std::thread::hardware_concurrency() << std::endl;
	std::cout << std::endl;
	std::cout  << "\t\t" << 1000 << "\t\t" << 10000 << "\t\t" << 10000 << "\t\t" << 100000 << std::endl;

	
	for (int i = 1; i <= 16; i *= 2)
		std::cout << i << " потоков\t" << VecSum(v1000_1, v1000_2, i) << "s\t" << VecSum(v10000_1, v10000_2, i) << "s\t" \
		<< VecSum(v100000_1, v100000_2, i) << "s\t" << VecSum(v1000000_1, v1000000_2, i) << 's' << std::endl;


	return EXIT_SUCCESS;
}


void Summing(std::vector<int>& result, std::vector<int>& v1, std::vector<int> v2, int start, int end)
{
	for (int i = start; i < end; ++i)
		result[i] = v1[i] + v2[i];
}

double VecSum(std::vector<int>& v1, std::vector<int>& v2, int threadsNumber)
{
	double time;

	auto start = std::chrono::steady_clock::now();
	std::vector<int> result(v1.size(), 0);
	std::vector<std::thread> threadVec;
	int partDiv = v1.size() / threadsNumber;

	for (int i = 0; i < threadsNumber; ++i)
	{
		int start = i * partDiv;
		int end = (i == threadsNumber - 1) ? v1.size() : start + partDiv;
		threadVec.emplace_back(Summing, std::ref(result), std::ref(v1), std::ref(v2), start, end);
	}

	for (auto& th : threadVec)
		th.join();
	auto end = std::chrono::steady_clock::now();
	std::chrono::duration<double> elapsed_seconds = end - start;
	time = elapsed_seconds.count();

	return time;
}