// 인벤토리 시스템

#include <iostream>
#include <string>
#include <algorithm>

using namespace std;

// 아이템 클래스
class Item {
private:
	string name_; // 아이템 이름
	int price_; // 아이템 가격

public:
	// 기본 생성자
	Item() {
		name_ = "";
		price_ = 0;
	}

	// 매개변수 생성자
	Item(const string& name, int price) {
		name_ = name;
		price_ = price;
	}

	// 아이템 정보 출력
	void PrintInfo() const {
		cout << "[이름: " << name_ << ", 가격: " << price_ << "G]" << endl;
	}

	// getter 함수(private 변수를 안전하게 꺼내는 용도)
	const string& GetName() const { return name_; }
	int GetPrice() const { return price_; }

	// 아이템 제거(리셋)
	void Clear() {
		name_ = "";
		price_ = 0;
	}
};

// [도전 기능] 비교 함수 선언(정렬 기능에 필요함)
bool compareItemsByPrice(const Item& a, const Item& b);

// 템플릿 선언(인벤토리 클래스)
template <typename T>
// 인벤토리 클래스
class Inventory {
private:
	T* pItems_; // 아이템을 저장할 배열(포인터)
	int capacity_; // 인벤토리의 최대 공간의 크기
	int size_; // 인벤토리에 저장된 아이템 개수

public:
	// 기본 생성자 (최대 공간 10으로 설정)
	Inventory(int capacity = 10) {
		if (capacity <= 0) capacity_ = 1; // 공간이 0 이하이면 강제로 1로 확장(최소 크기 보장)
		else capacity_ = capacity;

		size_ = 0; // 저장된 아이템 X
		pItems_ = new T[capacity_]; // 배열 생성
	}

	// 소멸자 (메모리 정리)
	~Inventory() {
		delete[] pItems_; // 배열 삭제(메모리 반납해서 메모리 누수 방지)
		pItems_ = nullptr; // 포인터 초기화
	}

	// [도전 기능] 복사 생성자(인벤토리 복사용)
	Inventory(const Inventory<T>& other) {
		capacity_ = other.capacity_; // 최대 공간 크기 복사
		size_ = other.size_; // 저장된 아이템 개수 복사
		pItems_ = new T[capacity_]; // 새로운 배열 생성

		// 데이터 복사
		for (int i = 0; i < size_; ++i) {
			pItems_[i] = other.pItems_[i];
		}
		cout << "\n* 인벤토리 복사 완료" << endl;
	}

	// [도전 기능] 대입 함수 (기존 인벤토리에 다른 인벤토리 덮어쓰기)
	void Assign(const Inventory<T>& other) {
		// 자기 자신을 복사하지 않도록 방지
		if (this == &other) return;

		// 기존에 있던 메모리 삭제
		delete[] pItems_;

		// 새롭게 복사(배열, 최대 크기, 개수)
		capacity_ = other.capacity_;
		size_ = other.size_;
		pItems_ = new T[capacity_];

		// 데이터 복사
		for (int i = 0; i < size_; i++) {
			pItems_[i] = other.pItems_[i];
		}
	}

	// [도전 기능] 인벤토리 자동 확장
	void Resize(int newCapacity) {
		// 공간이 남으면 다시 반환
		if (newCapacity <= capacity_) return;

		// 새로운 배열 생성
		T* newItems = new T[newCapacity];

		// 기존에 있던 데이터 복사
		for (int i = 0; i < size_; i++) {
			newItems[i] = pItems_[i];
		}

		// 기존 데이터 삭제
		delete[] pItems_;

		// 포인터 교체
		pItems_ = newItems;
		capacity_ = newCapacity;

		cout << "\n* 인벤토리 확장됨: " << capacity_ << endl;
	}


	// size_를 통해 인벤토리 관리를 하도록 설정
	// 아이템 추가 함수
	void AddItem(const T& item) {
		// [도전 기능] 자동 확장(Resize)을 위한 기능 업그레이드
		if (size_ >= capacity_) {
			cout << "\n* 인벤토리가 가득해서 자동으로 확장합니다." << endl;
			Resize(capacity_ * 2); // 최대 크기가 가득차면 Resize를 호출해서 2배로 늘리기
		}

		// 아이템 추가
		pItems_[size_] = item;
		size_++;
	}

	// 아이템 제거 함수
	void RemoveLastItem() { 
		// 아이템이 없으면 비어있다고 알리기
		if (size_ == 0) {
			cout << "\n* 인벤토리가 비어있습니다." << endl;
			return;
		}

		// 아이템 제거(값 초기화)
		pItems_[size_ - 1].Clear();
		size_--;
	}

	// 인벤토리 크기 반환 함수(Get 함수)
	int GetSize() const {
		return size_;
	}

	// 인벤토리 최대 용량 반환(Get 함수)
	int GetCapacity() const {
		return capacity_;
	}

	// 모든 아이템 정보 출력(size_ 크기만큼 for문 이용해서 출력)
	void PrintAllItems() const {
		cout << "<<<인벤토리>>>" << endl;

		// 아이템 개수만큼 출력
		for (int i = 0; i < size_; i++) {
			pItems_[i].PrintInfo();
		}
	}

	// [도전 기능] 정렬 기능 함수 
	void SortItems() {
		sort(pItems_, pItems_ + size_, compareItemsByPrice);
	}
};

// [도전 기능] 비교 함수
//두 Item 객체를 받아 가격을 기준으로 어떤 것이 먼저 와야 하는지 판단
bool compareItemsByPrice(const Item& a, const Item& b) {
	return a.GetPrice() < b.GetPrice();
}


int main() {
	Inventory<Item>* itemInventory = new Inventory<Item>();
 
	// 아이템 직접 생성
	Item sword("철검", 500);
	Item potion("포션", 50);
	Item shield("방패", 300);
	Item hammer("망치", 600);
	Item shoes("신발", 100);

	// 인벤토리에 추가
	itemInventory->AddItem(sword);
	itemInventory->AddItem(potion);
	itemInventory->AddItem(shield);
	itemInventory->AddItem(hammer);
	itemInventory->AddItem(shoes);

	// 모든 아이템 출력
	cout << "\n* 정렬하기 전 아이템" << endl;
	itemInventory->PrintAllItems();
	cout << "* 아이템 Capacity : " << itemInventory->GetCapacity() << endl;

	// [도전 기능] 아이템 정렬하기
	itemInventory->SortItems();
	cout << "\n* 정렬 후 아이템(기준: G)" << endl;
	itemInventory->PrintAllItems();
	cout << "* 아이템 Capacity : " << itemInventory->GetCapacity() << endl;

	// 아이템 제거
	itemInventory->RemoveLastItem();
	cout << "\n * 제거 후 아이템" << endl;
	itemInventory->PrintAllItems();
	cout << "* 아이템 Capacity : " << itemInventory->GetCapacity() << endl;

	// 자동 확장 테스트
	cout << "\n인벤토리 자동 확장 테스트 진행" << endl;
	cout << "* 현재 아이템 Capacity : " << itemInventory->GetCapacity() << endl;
	
	itemInventory->Resize(15);
	cout << "* 현재 아이템 Capacity : " << itemInventory->GetCapacity() << endl;
	for (int i = 0; i < 14; ++i) {
		itemInventory->AddItem(Item("아이템" + std::to_string(i), i * 100));
	}
	itemInventory->PrintAllItems();
	cout << "* 아이템 Capacity : " << itemInventory->GetCapacity() << endl;

	// 복사 테스트
	cout << "\n인벤토리 복사 테스트 진행(복사한 인벤토리에 폭탄 추가)" << endl;
	Inventory<Item>* itemInventory2 = new Inventory<Item>(*itemInventory);
	Item bomb("폭탄", 150);
	itemInventory2->AddItem(bomb);
	cout << "\n* 폭탄 아이템 추가" << endl;
	itemInventory2->PrintAllItems();
	cout << "* 아이템 Capacity : " << itemInventory->GetCapacity() << endl;

	// 메모리 해제
	delete itemInventory;
	delete itemInventory2;

	return 0;
}