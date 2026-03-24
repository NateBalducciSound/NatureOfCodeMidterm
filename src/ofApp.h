#pragma once
#include "ofMain.h"
#include "ofxMaxim.h"
#include "ofxGui.h"
#include "Plant.h"

struct Firefly {
	ofPoint pos;
	float alpha = 255;
};

struct Creature {
	ofPoint pos;
	float speed, angle, size, noiseSeed;
	ofColor color;

	void setup() {
		pos.set(ofRandom(-1000, 1000), ofRandom(20, 150), ofRandom(-1000, 1000));
		speed = ofRandom(1, 3);
		angle = ofRandom(TWO_PI);
		color.setHsb(ofRandom(255), 200, 255);
		size = ofRandom(10, 20);
		noiseSeed = ofRandom(1000);
	}

	void update() {
		angle += ofSignedNoise(ofGetElapsedTimef() * 0.5, noiseSeed) * 0.1;
		pos.x += cos(angle) * speed;
		pos.z += sin(angle) * speed;
		pos.y += ofSignedNoise(ofGetElapsedTimef() * 0.2, noiseSeed + 500) * 1.0;
		if (pos.x > 1500) pos.x = -1500;
		if (pos.x < -1500) pos.x = 1500;
		if (pos.z > 1500) pos.z = -1500;
		if (pos.z < -1500) pos.z = 1500;
	}

	void draw() {
		ofSetColor(color);
		ofPushMatrix();
		ofTranslate(pos);
		ofRotateDeg(ofRadToDeg(angle), 0, 1, 0);
		ofDrawSphere(0, 0, 0, size * 0.5);
		float flap = sin(ofGetElapsedTimef() * 10) * 45;
		ofSetColor(color, 150);
		ofPushMatrix();
			ofRotateDeg(flap, 0, 0, 1);
			ofDrawBox(size, 2, size * 0.8);
		ofPopMatrix();
		ofPushMatrix();
			ofRotateDeg(-flap, 0, 0, 1);
			ofDrawBox(-size, 2, size * 0.8);
		ofPopMatrix();
		ofPopMatrix();
	}
};

class ofApp : public ofBaseApp {
public:
	void setup();
	void update();
	void draw();
	void keyPressed(int key);
	void keyReleased(int key);
	void audioOut(ofSoundBuffer & outBuffer);
	void regenerateForest();
	void killAllSound();

	ofCamera cam;
	ofVec3f currentPos, targetPos;
	float currentRotY, targetRotY, currentRotX, targetRotX;
	bool w, a, s, d, left, right, up, down;

	vector<Plant> forest;
	vector<Firefly> fireflies;
	vector<Creature> creatures;

	int sampleRate = 44100;

	ofxPanel gui;
	ofxFloatSlider fogDensity, globalVolume, noteLength;
	ofxIntSlider forestDensity, scaleSelection;
	ofxLabel scaleLabel;
	ofxButton regenerateBtn, killSoundBtn;
};
