#include "ofApp.h"

void ofApp::setup() {
	ofSetVerticalSync(true);
	ofEnableDepthTest();
	ofSetBackgroundColor(5, 10, 5);

	// Movement/Rotation State
	w = a = s = d = false;
	left = right = up = down = false;

	targetPos.set(0, 100, 500);
	currentPos = targetPos;
	targetRotY = targetRotX = currentRotY = currentRotX = 0;

	// GUI
	gui.setup("L-Forest", "settings.xml", 20, 20);
	gui.add(fogDensity.setup("Fog Amount", 0.003, 0, 0.01));
	gui.add(globalVolume.setup("Audio Volume", 0.1, 0, 0.5));
	gui.add(forestDensity.setup("Tree Density", 65, 10, 250));
	gui.add(noteLength.setup("Note Release (ms)", 1000, 50, 5000));
	gui.add(scaleSelection.setup("Scale Selector", 0, 0, 5));
	gui.add(scaleLabel.setup("Scale", "Major"));
	gui.add(regenerateBtn.setup("REGENERATE FOREST"));
	gui.add(killSoundBtn.setup("KILL ALL SOUND"));

	regenerateBtn.addListener(this, &ofApp::regenerateForest);
	killSoundBtn.addListener(this, &ofApp::killAllSound);

	regenerateForest();

	maxiSettings::sampleRate = sampleRate;
	ofSoundStreamSettings settings;
	settings.setOutListener(this);
	settings.sampleRate = sampleRate;
	settings.numOutputChannels = 2;
	settings.bufferSize = 512;
	ofSoundStreamSetup(settings);
}

void ofApp::regenerateForest() {
	forest.clear();
	fireflies.clear();
	creatures.clear();
	for(int i=0; i<forestDensity; i++) {
		Plant p;
		p.setup(ofRandom(-1400, 1400), ofRandom(-1400, 1400));
		forest.push_back(p);
	}
	for(int i=0; i<15; i++) {
		Creature c;
		c.setup();
		creatures.push_back(c);
	}
}

void ofApp::update() {
	//Rotation target update
	float rotStep = 1.5;
	if(left) targetRotY += rotStep;
	if(right) targetRotY -= rotStep;
	if(up) targetRotX += rotStep;
	if(down) targetRotX -= rotStep;

	//Position target update
	float speed = 6.0;
	ofVec3f moveDir(0, 0, 0);
	if(w) moveDir += cam.getLookAtDir();
	if(s) moveDir -= cam.getLookAtDir();
	if(a) moveDir -= cam.getSideDir();
	if(d) moveDir += cam.getSideDir();
	moveDir.y = 0;
	if(moveDir.length() > 0) targetPos += moveDir.getNormalized() * speed;

	//Smooth Camera
	currentPos = currentPos.getInterpolated(targetPos, 0.1);
	currentRotY = ofLerp(currentRotY, targetRotY, 0.1);
	currentRotX = ofLerp(currentRotX, targetRotX, 0.1);

	cam.setPosition(currentPos);
	cam.setOrientation(ofQuaternion());
	cam.rotateDeg(currentRotY, 0, 1, 0);
	cam.rotateDeg(currentRotX, 1, 0, 0);

	// 4. Update Creatures
	for(auto &c : creatures) c.update();

	// slider call for scale
	if (scaleSelection == 0) scaleLabel = "Major";
	else if (scaleSelection == 1) scaleLabel = "Minor";
	else if (scaleSelection == 2) scaleLabel = "Dorian";
	else if (scaleSelection == 3) scaleLabel = "Lydian";
	else if (scaleSelection == 4) scaleLabel = "Phrygian";
	else if (scaleSelection == 5) scaleLabel = "Locrian";

	//plant notes
	for(auto &p : forest) {
		float dist = ofDist(currentPos.x, currentPos.z, p.pos.x, p.pos.z);
		if(dist < 70 && !p.isTriggered) {
			p.trigger(scaleSelection);
			Firefly f;
			f.pos = p.pos + ofPoint(0, 80, 0);
			fireflies.push_back(f);
		} else if (dist > 100) {
			p.isTriggered = false;
		}
	}

	for(int i=fireflies.size()-1; i>=0; i--) {
		fireflies[i].alpha -= 1.2;
		fireflies[i].pos.y += 0.7;
		if(fireflies[i].alpha <= 0) fireflies.erase(fireflies.begin() + i);
	}
}

void ofApp::draw() {
	// Setup Fog
	glEnable(GL_FOG);
	GLfloat fogCol[4] = {0.02, 0.05, 0.03, 1.0};
	glFogfv(GL_FOG_COLOR, fogCol);
	glFogf(GL_FOG_DENSITY, fogDensity);
	glFogi(GL_FOG_MODE, GL_EXP2);

	cam.begin();

	// Ground
	ofSetColor(15, 25, 35);
	ofRotateXDeg(90);
	ofDrawPlane(0, 0, 5000, 5000);
	ofRotateXDeg(-90);

	// Draw Forest
	for(auto &p : forest) p.draw();

	// Draw Creatures
	for(auto &c : creatures) c.draw();

	// Draw Fireflies
	ofEnableBlendMode(OF_BLENDMODE_ADD);
	for(auto &f : fireflies) {
		ofSetColor(255, 255, 180, f.alpha);
		ofDrawSphere(f.pos, 3);
	}
	ofDisableBlendMode();

	cam.end();
	glDisable(GL_FOG);


	ofDisableDepthTest();
	gui.draw();
	ofEnableDepthTest();
}

void ofApp::killAllSound() {
	for(auto &p : forest) {
		p.env.trigger = 0;
		p.env.attackphase = 0;
		p.env.decayphase = 0;
		p.env.sustainphase = 0;
		p.env.releasephase = 0;
		p.env.amplitude = 0;
		p.isTriggered = false;
	}
}

void ofApp::audioOut(ofSoundBuffer & outBuffer) {
	float decayMult = pow(0.001, 1.0 / (fmax((float)noteLength, 5.0f) * 0.001 * sampleRate));
	for (size_t i = 0; i < outBuffer.getNumFrames(); i++) {
		float mix = 0;
		for(auto &p : forest) {
			p.env.decay = decayMult;
			p.env.release = decayMult;
			mix += p.getSample();
		}
		outBuffer.getSample(i, 0) = mix * globalVolume;
		outBuffer.getSample(i, 1) = mix * globalVolume;
	}
}

void ofApp::keyPressed(int key) {
	if(key == 'w') w = true;
	if(key == 's') s = true;
	if(key == 'a') a = true;
	if(key == 'd') d = true;
	if(key == OF_KEY_LEFT) left = true;
	if(key == OF_KEY_RIGHT) right = true;
	if(key == OF_KEY_UP) up = true;
	if(key == OF_KEY_DOWN) down = true;
}

void ofApp::keyReleased(int key) {
	if(key == 'w') w = false;
	if(key == 's') s = false;
	if(key == 'a') a = false;
	if(key == 'd') d = false;
	if(key == OF_KEY_LEFT) left = false;
	if(key == OF_KEY_RIGHT) right = false;
	if(key == OF_KEY_UP) up = false;
	if(key == OF_KEY_DOWN) down = false;
}
