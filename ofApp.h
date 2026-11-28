#pragma once

#include "ofMain.h"

//ball
struct Ball {
	float x, y;   //postition on canvas
	float vx, vy;  //ball speed
	int level;  
	bool alive; //false = removed after merging
};

class ofApp : public ofBaseApp{

	public:
		void setup();
		void update();
		void draw();

		void keyPressed(int key);

		float radiusOf(int level);
		ofColor colorOf(int level);

		vector<Ball> balls;
		float dropX;
		int nextLevel;


		//void keyReleased(int key);
		//void mouseMoved(int x, int y );
		//void mouseDragged(int x, int y, int button);
		//void mousePressed(int x, int y, int button);
		//void mouseReleased(int x, int y, int button);
		//void mouseEntered(int x, int y);
		//void mouseExited(int x, int y);
		//void windowResized(int w, int h);
		//void dragEvent(ofDragInfo dragInfo);
		//void gotMessage(ofMessage msg);
		
};
