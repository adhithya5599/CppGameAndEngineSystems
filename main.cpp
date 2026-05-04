#define _CRTDBG_MAP_ALLOC

#include <stdlib.h>
#include <crtdbg.h>

#include <string.h>

#include <algorithm>
#include <vector>

#include <iostream>

// base class
class GameActor
{
public:
	virtual ~GameActor() {}
	virtual void			Update() { }
	virtual const char *	getActorType() const = 0;
};

// a derived class
class PlayerActor : public GameActor
{
public:
	PlayerActor(const char * i_pName)
		: m_pName(_strdup(i_pName ? i_pName : "Generic"))
	{
		// I have added this ActorNumber counter such that
		// every instance of PlayerActor created will have a unique
		// actor number (m_ActorNumber). This may aid you in debugging
		// the crashes and memory leaks.
		static int ActorNumber = 0;
		m_ActorNumber = ActorNumber++;
	}
	
	PlayerActor(const PlayerActor& playerActor)
		:m_pName(_strdup(playerActor.m_pName)),
		m_ActorNumber(playerActor.m_ActorNumber)
	{

		printf("Copy Constructor Called\n");
	}

	PlayerActor& operator=(const PlayerActor& playerActor)
	{
		if (this != &playerActor)
		{
			free(const_cast<char*>(m_pName));
			m_pName = _strdup(playerActor.m_pName);
			m_ActorNumber = playerActor.m_ActorNumber;
		}
		return *this;
	}

	PlayerActor(PlayerActor&& playerActor) noexcept
		: m_pName(playerActor.m_pName),
		m_ActorNumber(playerActor.m_ActorNumber)
	{
		playerActor.m_pName = nullptr;
	}

	PlayerActor& operator=(PlayerActor&& playerActor) noexcept
	{
		if (this != &playerActor)
		{
			free(const_cast<char*>(m_pName));
			m_pName = playerActor.m_pName;
			m_ActorNumber = playerActor.m_ActorNumber;
			playerActor.m_pName = nullptr;
		}
		return *this;
	}

	~PlayerActor()
	{
		//printf("Destructor Called\n");
		free( const_cast<char *>(m_pName) );
	}

	void Update()
	{
		printf("Updating %s.\n", m_pName);
	}

	const char *			getActorType() const	{ return "Player"; }
	const char *			getName() const			{ return m_pName; }
private:
	int						m_ActorNumber;
	const char *			m_pName;
};


// Function declarations for our test problems
void Test0();
void Test1();
void Test2();
void Test3();

int main()
{
	// Your assignment is to fix all the warnings, crashes and memory leaks
	// that happen when running this program.
	
	// Each function may have specific requirements as to how any issue
	// within need to be resolved.

	Test0();
	Test1();
	Test2();
	Test3();

#if defined _DEBUG
	// This should not emit any messages about memory leaks.
	_CrtDumpMemoryLeaks();
#endif // _DEBUG
	return 0;
}

void Test0()
{
	// This function should work, not crashing or generating any memory leaks
	PlayerActor Joe("Joe");

	Joe.Update();
}

void Test1()
{
	// fix the issues with this sample code
	// by ONLY making changes to the PlayerActor class.
	// No changes can be made to this code
	//_CrtSetDbgFlag(_CRTDBG_ALLOC_MEM_DF | _CRTDBG_LEAK_CHECK_DF);
	std::vector<PlayerActor> TestActors;

	TestActors.push_back( PlayerActor( "Player1" ) );
	TestActors.push_back( PlayerActor( "Player2" ) );
	TestActors.push_back( PlayerActor( "Player3" ) );
	TestActors.push_back( PlayerActor( "Player4" ) );

	std::random_shuffle( TestActors.begin(), TestActors.end() );

	for (auto iter = TestActors.begin(); iter != TestActors.end(); ++iter)
	{
		// do something interesting with our PlayerActors
		iter->Update();
	}
}

void Test2()
{
	// fix the memory leaks caused by this sample code
	// by ONLY making changes to this function
	// No changes can be made to the PlayerActor class
	// Hint: You probably want to use _CrtDumpMemoryLeaks()
	// but maybe not inside the function. Why?

	std::vector<PlayerActor *> TestPlayerActorPtrs;

	TestPlayerActorPtrs.push_back( new PlayerActor( "Player1" ) );
	TestPlayerActorPtrs.push_back( new PlayerActor( "Player2" ) );
	TestPlayerActorPtrs.push_back( new PlayerActor( "Player3" ) );
	TestPlayerActorPtrs.push_back( new PlayerActor( "Player4" ) );

	for (auto iter = TestPlayerActorPtrs.begin(); iter != TestPlayerActorPtrs.end(); ++iter)
	{
		// do something interesting with our PlayerActors
		if(*iter)
			(*iter)->Update();
	}
	for (auto iter = TestPlayerActorPtrs.begin(); iter != TestPlayerActorPtrs.end(); iter++)
	{
		delete* iter;
	}
	TestPlayerActorPtrs.clear();
}

void Test3()
{
	// fix the memory leaks caused by this sample code
	// by first copying your fix for Test2, then adding 
	// changes to the GameActor class to finish fixing the memory leak.
	// Hint: You probably want to use _CrtDumpMemoryLeaks()

	std::vector<GameActor*> TestGameActorPtrs;

	TestGameActorPtrs.push_back(new PlayerActor("Player1"));
	TestGameActorPtrs.push_back(new PlayerActor("Player2"));
	TestGameActorPtrs.push_back(new PlayerActor("Player3"));
	TestGameActorPtrs.push_back(new PlayerActor("Player4"));

	for (auto iter = TestGameActorPtrs.begin(); iter != TestGameActorPtrs.end(); ++iter)
	{
		// do something interesting with our PlayerActors
		if (*iter)
			(*iter)->Update();
	}
	for (auto iter = TestGameActorPtrs.begin(); iter != TestGameActorPtrs.end(); ++iter)
	{
		if (*iter)
			delete* iter;
	}
	TestGameActorPtrs.clear();
}