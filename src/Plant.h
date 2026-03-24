//
//  Plant.h
//  NatureOfCodeMidterm
//
//  Created by Nathan Balducci on 3/23/26.
//

#pragma once
#include "ofMain.h"
#include "ofxMaxim.h"

class Plant {
public:
	ofPoint pos;
	float seed, pitch;
	bool isTriggered = false;
	ofColor color;
	int timbreType = 0;
	float initialRotation;

	// Maximillian objects for each plant
	maxiOsc osc;
	maxiEnv env;

	void setup(float x, float z) {
		pos.set(x, 0, z);
		seed = ofRandom(0, 1000);
		initialRotation = ofRandom(0, 360);
		randomizeNote(0); // Default to Major on spawn

		env.trigger = 0;
		env.amplitude = 0;
		env.attack = 0.001;
		env.decay = 0.9999;
		env.sustain = 0;
		env.release = 0.999;
	}

	void randomizeNote(int scaleType) {
		vector<float> scale;
		float root = 110.0; // A2


		vector<int> intervals;
		if (scaleType == 0) intervals = {0, 2, 4, 5, 7, 9, 11, 12}; // Major
		else if (scaleType == 1) intervals = {0, 2, 3, 5, 7, 8, 10, 12}; // Minor
		else if (scaleType == 2) intervals = {0, 2, 3, 5, 7, 9, 10, 12}; // Dorian
		else if (scaleType == 3) intervals = {0, 2, 4, 6, 7, 9, 11, 12}; // Lydian
		else if (scaleType == 4) intervals = {0, 1, 3, 5, 7, 8, 10, 12}; // Phrygian
		else if (scaleType == 5) intervals = {0, 1, 3, 5, 6, 8, 10, 12}; // Locrian
		else intervals = {0, 2, 4, 7, 9, 12};

		for(int i=0; i<3; i++) { // Three octaves
			for(int semi : intervals) {
				scale.push_back(root * pow(2.0, (semi + i*12) / 12.0));
			}
		}

		pitch = scale[(int)ofRandom(0, scale.size())];
		timbreType = (int)ofRandom(0, 4);
		color.setHsb(ofRandom(255), 180, 200);
	}

	void trigger(int scaleType) {
		randomizeNote(scaleType);
		// Force the ADSR phases to reset for reliable re-triggering
		env.trigger = 1;
		env.attackphase = 1;
		env.decayphase = 0;
		env.sustainphase = 0;
		env.releasephase = 0;
		env.amplitude = 0;
		isTriggered = true;
	}

	double getSample() {
		double sig = 0;
		if (timbreType == 0) sig = osc.sinewave(pitch);
		else if (timbreType == 1) sig = osc.triangle(pitch);
		else if (timbreType == 2) sig = osc.saw(pitch);
		else if (timbreType == 3) sig = osc.square(pitch);

		double out = env.adsr(sig, env.attack, env.decay, env.sustain, env.release, 1, env.trigger);
		env.trigger = 0;
		return out;
	}

	void draw3DPlant(float len, float thick, int depth) {
		if (depth > 4) {
			ofSetColor(255, 100, 150, 200);
			ofDrawSphere(0, 0, 0, thick * 3);
			return;
		}

		float sway = ofNoise(ofGetElapsedTimef() * 0.3, seed, depth) * 15;

		ofSetColor(color.r - depth*10, color.g - depth*5, color.b - depth*10);

		// Draw main branch as a cylinder
		ofPushMatrix();
			ofRotateXDeg(sway * 0.2);
			ofDrawCylinder(0, len/2, 0, thick, len);
			ofTranslate(0, len, 0);

			// Left Branch
			ofPushMatrix();
				ofRotateDeg(25 + sway, 1, 0, 1);
				draw3DPlant(len * 0.75, thick * 0.7, depth + 1);
			ofPopMatrix();

			// Right Branch
			ofPushMatrix();
				ofRotateDeg(-25 - sway, 0, 1, 1);
				draw3DPlant(len * 0.75, thick * 0.7, depth + 1);
			ofPopMatrix();

			// Middle/Forward Branch for more 3D look
			ofPushMatrix();
				ofRotateDeg(sway, 0, 0, 1);
				draw3DPlant(len * 0.6, thick * 0.7, depth + 1);
			ofPopMatrix();
		ofPopMatrix();
	}

	void draw() {
		ofPushMatrix();
		ofTranslate(pos);
		ofRotateDeg(initialRotation, 0, 1, 0);
		draw3DPlant(200, 10, 0);
		ofPopMatrix();
	}
};
