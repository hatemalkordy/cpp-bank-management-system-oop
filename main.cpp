#include <iostream>
#include "clsLoginScreen.h"

using namespace std;


int main() {

	// Here whin you put logout will show login screen
	while (true)
	{
		if (!clsLoginScreen::ShowLoginScreen())
		{
			break;
		}
	}

	
	system("pause>0");
    return 0;
}
