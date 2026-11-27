/*
 * Copyright 2014 Xavier Hosxe
 *
 * Author: Xavier Hosxe (xavier <dot> hosxe
 *                      (at) g m a i l <dot> com)
 *
 * This program is free software: you can redistribute it and/or modify
 * it under the terms of the GNU General Public License as published by
 * the Free Software Foundation, either version 3 of the License, or
 * (at your option) any later version.
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 * You should have received a copy of the GNU General Public License
 * along with this program.  If not, see <http://www.gnu.org/licenses/>.
 */


#ifndef ENVELOPPEABTRACT_H_INCLUDED
#define ENVELOPPEABTRACT_H_INCLUDED

#include <stdlib.h>
#include "JuceHeader.h"
#include "EnveloppeListener.h"

namespace juce { class MouseEvent; }

#define CIRCLE_RAY 5
#define MARGIN_VERTICAL 8
#define MARGIN_HORIZONTAL 8

#define RIGHT_TEXT_SIZE  120

enum MouseOverEnum {
    MOUSE_OVER_NONE = 0,
    MOUSE_OVER_X,
    MOUSE_OVER_Y,
};

class EnveloppePoint;

//==============================================================================


class EnveloppeAbstract : public Component
{
public:
	EnveloppeAbstract();
	~EnveloppeAbstract();

	void paint(Graphics&) override;
	virtual void resized() override;
	void updatePointPositions();
	void setXMax(float x) { xMax_ = x; }
	void mouseMove(const MouseEvent &event) override;
    void mouseDrag(const MouseEvent &event) override;
	void mouseDown(const MouseEvent &event) override;
	void mouseUp(const MouseEvent &event) override;
	void mouseExit(const MouseEvent &event) override;
    void mouseWheelMove(const MouseEvent& e, const MouseWheelDetails& wheel) override;

    // Can be implemented to deal with point value modification
	virtual void newXValue(int, float) {};
	virtual void newYValue(int, float) {};

	int getNumberOfPoints() const;
	float getX(int index) const;
	float getY(int index) const;
	void setX(int index, float x);
	void setY(int index, float y);

	virtual const char ** getPointSuffix() const = 0;
	virtual const char *getPointSuffix(int pointNumber, bool isX) const = 0;

	/**
	 * Enveloppe Listener Methods
	 */
	void addListener(EnveloppeListener *listener) {
		listeners_.push_back(listener);
	}

	void removeListener(EnveloppeListener *listener) {
		EnveloppeListenerList::iterator iterator = listeners_.begin();
		while (iterator != listeners_.end() && listeners_.size() > 0) {
			if (*iterator == listener) {
				iterator = listeners_.erase(iterator);
			}
			else {
				++iterator;
			}
		}
	}

	void notifyObservers(int pointNumber, bool isX) const {
		for (EnveloppeListenerList::const_iterator iterator = listeners_.begin(); iterator != listeners_.end(); ++iterator) {
			(*iterator)->enveloppeValueChanged(this, pointNumber, isX);
		}
	}


protected:
	OwnedArray<EnveloppePoint> pointList_;
	volatile int draggingPointIndex_;
	int overPointIndex_;
	EnveloppeListenerList listeners_;
    bool isMouseOverX() { return mouseOver_ == MOUSE_OVER_X;  }
    bool isMouseOverY() { return mouseOver_ == MOUSE_OVER_Y; }
private:
    int oldMouseX_, oldMouseY_;
	float xMax_;
	float scaleX_, scaleY_;
	float startDragX_, startDragY_;
    MouseOverEnum mouseOver_;

	JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(EnveloppeAbstract)

};


class EnveloppePoint {
public:
	EnveloppePoint(EnveloppeAbstract* myEnv, int index, float xMin, float xMax, float yMin, float yMax) {
		this->x_ = 0.0f;
		this->y_ = 0.0f;
		this->xMin_ = xMin;
		this->yMin_ = yMin;
		this->xMax_ = xMax;
		this->yMax_ = yMax;
		this->positionInComponentX_ = 0;
		this->positionInComponentY_ = 0;
		this->myEnv_ = myEnv;
		this->index_ = index;
	}
	void setX(float x, bool notification = true) {
		this->x_ = x > xMax_ ? xMax_ : (x < xMin_ ? xMin_ : x);
		if (notification) {
			this->myEnv_->newXValue(index_, this->x_);
		}
	}
	void setY(float y, bool notification = true) {
		this->y_ = y > yMax_ ? yMax_ : (y < yMin_ ? yMin_ : y);
		if (notification) {
			this->myEnv_->newYValue(index_, this->y_);
		}
	}

	void setXLockedValue(float value) { this->x_ = value; this->xMax_ = value; this->xMin_ = value; }
	void setYLockedValue(float value) { this->y_ = value; this->yMax_ = value; this->yMin_ = value; }
	bool isXLocked() { return juce::approximatelyEqual(this->xMax_, this->xMin_); };
	bool isYLocked() { return juce::approximatelyEqual(this->yMax_, this->yMin_); };
	float getX() { return this->x_; }
	float getY() { return this->y_; }
	float getPositionOnScreenX() { return this->positionInComponentX_; }
	float getPositionOnScreenY() { return this->positionInComponentY_; }
	void setPositionOnScreen(float xOnScreen, float yOnScreen) {
		this->positionInComponentX_ = xOnScreen;
		this->positionInComponentY_ = yOnScreen;
	}
private:
	float x_, xMin_, xMax_;
	float y_, yMin_, yMax_;
	float positionInComponentX_;
	float positionInComponentY_;
	EnveloppeAbstract *myEnv_;
	int index_;
};



#endif  // ENVELOPPEABTRACT_H_INCLUDED

