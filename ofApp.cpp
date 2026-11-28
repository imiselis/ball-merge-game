#include "ofApp.h"

//environment settings
const int GAME_W = 1024;
const int GAME_H = 768;
const int LEFT_WALL = 312;
const int RIGHT_WALL = 712;
const int FLOOR_Y = 720;
const float GRAVITY = 0.4f;
const int MAX_LEVEL = 7;

float ofApp::radiusOf(int level) {
	return 15.0f + level * 8.0f;
}

ofColor ofApp::colorOf(int level) {
	ofColor colors[] = {
		ofColor::red, ofColor::orange, ofColor::yellow, ofColor::green,
		ofColor::skyBlue, ofColor::blue, ofColor::purple, ofColor::pink
	};
	return colors[level];
}

//--------------------------------------------------------------
void ofApp::setup(){
	ofSetFrameRate(60);
	dropX = GAME_W / 2.0f;
	nextLevel = (int)ofRandom(0, 3);
}

//--------------------------------------------------------------
void ofApp::update(){

	//move view
	if (ofGetKeyPressed(OF_KEY_LEFT)) dropX -= 5;
	if (ofGetKeyPressed(OF_KEY_RIGHT)) dropX += 5;

	float r = radiusOf(nextLevel);
	if (dropX < LEFT_WALL + r) dropX = LEFT_WALL + r;
	if (dropX > RIGHT_WALL - r) dropX = RIGHT_WALL - r;

	//movement
	for (int i = 0; i < balls.size(); i++) {
		Ball & f = balls[i];
		float radius = radiusOf(f.level);

		f.vy += GRAVITY;
		f.x += f.vx;
		f.y += f.vy;
		f.vx *= 0.99f;

		//walls
		if (f.x - radius < LEFT_WALL) {
			f.x = LEFT_WALL + radius;
			f.vx = 0;
		}
		if (f.x + radius > RIGHT_WALL) {
			f.x = RIGHT_WALL - radius;
			f.vx = 0;
		}

		//floor
		if (f.y + radius > FLOOR_Y) {
			f.y = FLOOR_Y - radius;
			f.vy = 0;
		}
	}

		//ball vs ball
		for (int i = 0; i < balls.size(); i++) {
			for (int j = i + 1; j < balls.size(); j++) {
				if (!balls[i].alive || !balls[j].alive) continue;

				float dx = balls[j].x - balls[i].x;
				float dy = balls[j].y - balls[i].y;
				float dist = sqrt(dx * dx + dy * dy);
				if (dist < 0.01f) dist = 0.01f;
				float minDist = radiusOf(balls[i].level) + radiusOf(balls[j].level);

				if (dist < minDist) {
					bool sameLevel = balls[i].level == balls[j].level;

					if (sameLevel && balls[i].level < MAX_LEVEL) {
						//the merging part
						balls[i].x = (balls[i].x + balls[j].x) / 2;
						balls[i].y = (balls[i].y + balls[j].y) / 2;
						balls[i].level++;
						balls[i].vy = 0;
						balls[j].alive = false;
					}

					else {
					//no overlapping
					float overlap = minDist - dist;
					float nx = dx / dist;
					float ny = dy / dist;
					balls[i].x -= nx * overlap / 2;
					balls[i].y -= ny * overlap / 2;
					balls[j].x += nx * overlap / 2;
					balls[j].y += ny * overlap / 2;
					balls[i].vy *= 0.5f;
					balls[j].vy *= 0.5f;
					}
				}
			}
		}

	//get rid of merged balls
	for (int i = balls.size() - 1; i >= 0; i--) {
		if (!balls[i].alive) balls.erase(balls.begin() + i);

	}

}

//--------------------------------------------------------------
void ofApp::draw(){
	ofBackground(240);

	//scale game to center of screen
	float scale = ofMin(ofGetWidth() / (float)GAME_W, ofGetHeight() / (float)GAME_H);
	float offsetX = (ofGetWidth() - GAME_W * scale) / 2;
	float offsetY = (ofGetHeight() - GAME_H * scale) / 2;

	ofPushMatrix();
	ofTranslate(offsetX, offsetY);
	ofScale(scale, scale);

	//main container
	ofSetColor(0);
	ofDrawLine(LEFT_WALL, 0, LEFT_WALL, FLOOR_Y);
	ofDrawLine(RIGHT_WALL, 0, RIGHT_WALL, FLOOR_Y);
	ofDrawLine(LEFT_WALL, FLOOR_Y, RIGHT_WALL, FLOOR_Y);

	//preview of next ball
	ofSetColor(colorOf(nextLevel), 128);
	ofDrawCircle(dropX, 30, radiusOf(nextLevel));

	//all balls
	for (int i = 0; i < balls.size(); i++) {
		ofSetColor(colorOf(balls[i].level));
		ofDrawCircle(balls[i].x, balls[i].y, radiusOf(balls[i].level));
	}

	ofSetColor(80);
	ofSetDrawBitmapMode(OF_BITMAPMODE_MODEL);
	ofDrawBitmapString("LEFT/RIGHT to move, SPACE to drop", 10, 20);

	ofPopMatrix();
}

//--------------------------------------------------------------
void ofApp::keyPressed(int key){\
if (key == 'f') {
		ofToggleFullscreen();
	}
	if (key == ' ') {
		Ball f = { dropX, 60, 0, 0, nextLevel, true };
		balls.push_back(f);
		nextLevel = (int)ofRandom(0, 3);
	}
}

//--------------------------------------------------------------
//void ofApp::keyReleased(int key){

//}

//--------------------------------------------------------------
//void ofApp::mouseMoved(int x, int y ){

//}

//--------------------------------------------------------------
//void ofApp::mouseDragged(int x, int y, int button){

//}

//--------------------------------------------------------------
//void ofApp::mousePressed(int x, int y, int button){

//}

//--------------------------------------------------------------
//void ofApp::mouseReleased(int x, int y, int button){

//}

//--------------------------------------------------------------
//void ofApp::mouseEntered(int x, int y){

//}

//--------------------------------------------------------------
//void ofApp::mouseExited(int x, int y){

//}

//--------------------------------------------------------------
//void ofApp::windowResized(int w, int h){

//}

//--------------------------------------------------------------
//void ofApp::gotMessage(ofMessage msg){

//}

//--------------------------------------------------------------
//void ofApp::dragEvent(ofDragInfo dragInfo){ 

//}
