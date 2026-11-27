/*
 * Copyright 2017 Xavier Hosxe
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


#include "EnveloppeAbstract.h"

 //==============================================================================
EnveloppeAbstract::EnveloppeAbstract()
{
	// In your constructor, you should add any child components, and
	// initialise any special settings that your component needs.
	this->scaleX_ = 1;
	this->scaleY_ = 1;
	this->draggingPointIndex_ = -1;
	this->overPointIndex_ = -1;
	this->xMax_ = 4.0;
    this->mouseOver_ = MOUSE_OVER_NONE;
}

EnveloppeAbstract::~EnveloppeAbstract()
{
}

void EnveloppeAbstract::updatePointPositions() {
	float allX = 0;
	for (int p = 0; p < pointList_.size(); p++) {
		allX += pointList_[p]->getX();
	}

	allX = allX < this->xMax_ ? this->xMax_ : allX;
	scaleX_ = (getWidth() - MARGIN_HORIZONTAL - MARGIN_HORIZONTAL) / allX;
    scaleY_ = (float)(getHeight() - MARGIN_VERTICAL - MARGIN_VERTICAL);
	float offsetX = MARGIN_HORIZONTAL;
	for (int k = 0; k < pointList_.size(); k++) {
		float xPositionOnScreen = offsetX + pointList_[k]->getX() * scaleX_;
		float yPositionOnScreen = getHeight() - pointList_[k]->getY() * scaleY_ - MARGIN_VERTICAL;
		pointList_[k]->setPositionOnScreen(xPositionOnScreen, yPositionOnScreen);
		offsetX = xPositionOnScreen;
	}
}

void EnveloppeAbstract::paint(Graphics& g)
{
    updatePointPositions();


	float lineX = scaleX_;
	g.setColour(Colours::grey);
	while (lineX < getWidth() - MARGIN_HORIZONTAL) {
		g.drawVerticalLine((int)(lineX + MARGIN_HORIZONTAL), MARGIN_VERTICAL, (float)getHeight() - MARGIN_VERTICAL);
		lineX += scaleX_;
	}
	g.drawVerticalLine(MARGIN_HORIZONTAL, (float)MARGIN_VERTICAL, (float)getHeight() - MARGIN_VERTICAL);
	g.drawVerticalLine(getWidth() - MARGIN_HORIZONTAL, (float)MARGIN_VERTICAL, (float)getHeight() - MARGIN_VERTICAL);
	g.drawHorizontalLine(MARGIN_VERTICAL, (float)MARGIN_HORIZONTAL, (float)getWidth() - MARGIN_HORIZONTAL);
	g.drawHorizontalLine(getHeight() - MARGIN_VERTICAL, (float)MARGIN_HORIZONTAL, (float)getWidth() - MARGIN_HORIZONTAL);

	// Draw main enveloppe shape
	g.setColour(Colours::whitesmoke);
	Path path;
	path.startNewSubPath(pointList_[0]->getPositionOnScreenX(),
		pointList_[0]->getPositionOnScreenY());
	for (int p = 1; p < pointList_.size(); p++) {
		path.lineTo(pointList_[p]->getPositionOnScreenX(),
			pointList_[p]->getPositionOnScreenY());
	}
	g.setColour(Colours::whitesmoke);
	g.strokePath(path, PathStrokeType(1.8f, PathStrokeType::beveled, PathStrokeType::rounded));

	// Back to bottom
	path.lineTo(pointList_[pointList_.size() - 1]->getPositionOnScreenX(),
		pointList_[0]->getPositionOnScreenY());

	// Back to first point
	path.lineTo(pointList_[0]->getPositionOnScreenX(),
		pointList_[0]->getPositionOnScreenY());
	g.setColour(Colour(0x33bbbbbb));
	g.fillPath(path);


    for (int p = 1; p < pointList_.size(); p++) {
        if (draggingPointIndex_ == p || overPointIndex_ == p) {

            if (isMouseOverX() || (draggingPointIndex_ == p && !pointList_[p]->isXLocked())) {
                g.setColour(Colours::yellow);
            }
            else {
                g.setColour(Colours::whitesmoke);
            }
            g.drawHorizontalLine((int)pointList_[p]->getPositionOnScreenY(), (float)MARGIN_HORIZONTAL, (float)getWidth() - MARGIN_HORIZONTAL);

            if (isMouseOverY() || (draggingPointIndex_ == p && !pointList_[p]->isYLocked())) {
                g.setColour(Colours::yellow);
            }
            else {
                g.setColour(Colours::whitesmoke);
            }
            g.drawVerticalLine((int)pointList_[p]->getPositionOnScreenX(), (float)MARGIN_VERTICAL, (float)getHeight() - MARGIN_VERTICAL);

            g.setColour(Colours::yellow);
            if (draggingPointIndex_ == p) {
                g.fillEllipse((float)pointList_[p]->getPositionOnScreenX() - CIRCLE_RAY,
                    (float)pointList_[p]->getPositionOnScreenY() - CIRCLE_RAY,
                    CIRCLE_RAY*2.0f, CIRCLE_RAY*2.0f);
            }
            else {
                g.drawEllipse((float)pointList_[p]->getPositionOnScreenX() - CIRCLE_RAY,
                    (float)pointList_[p]->getPositionOnScreenY() - CIRCLE_RAY,
                    CIRCLE_RAY * 2.0f, CIRCLE_RAY * 2.0f, 1.0f);
            }
		}
        else {
            g.setColour(Colours::whitesmoke);

            g.fillEllipse((float)pointList_[p]->getPositionOnScreenX() - 2,
                (float)pointList_[p]->getPositionOnScreenY() - 2,
                5.0f, 5.0f);
        }
	}
}


void EnveloppeAbstract::mouseMove(const MouseEvent &event) {
    if (abs(oldMouseX_ - event.x) <= 2 && abs(oldMouseY_ - event.y) <= 2) {
        // Prevent switching point when mouse wheel
        return;
    }

    oldMouseX_ = event.x;
    oldMouseY_ = event.y;

    float smallestDistance = 999999999999;
    MouseOverEnum oldMouseOver = mouseOver_;
    int oldOverPointIndex = overPointIndex_;


    // Distance to lines
    for (int p = 0; p < pointList_.size(); p++) {

        if (pointList_[p]->isXLocked() && pointList_[p]->isYLocked()) {
            continue;
        }

        float distanceX = abs(event.x - pointList_[p]->getPositionOnScreenX());
        float distanceY = abs(event.y - pointList_[p]->getPositionOnScreenY());
        // Handicap for far distance
        float distance = sqrt(distanceX * distanceX + distanceY * distanceY) / getWidth();
        distanceX += distance * 20;
        distanceY += distance * 20;

        if (distanceX < smallestDistance) {
            if (!pointList_[p]->isYLocked()) {
                mouseOver_ = MOUSE_OVER_Y;
            }
            else {
                mouseOver_ = MOUSE_OVER_X;
            }
            overPointIndex_ = p;
            smallestDistance = distanceX;
        }

        if (distanceY < smallestDistance) {
            //if (distanceY == smallestDistance && distanceX <= abs(event.x - pointList_[closestPoint]->getPositionOnScreenX())) {
            //    DBG("ICI");
            //}
            if (!pointList_[p]->isXLocked()) {
                mouseOver_ = MOUSE_OVER_X;
            }
            else {
                mouseOver_ = MOUSE_OVER_Y;
            }
            overPointIndex_ = p;
            smallestDistance = distanceY;
        }
    }

    if (oldOverPointIndex != overPointIndex_ || oldMouseOver != mouseOver_) {
		repaint();
	}
    return;
}

void EnveloppeAbstract::mouseExit(const MouseEvent&) {
    this->mouseOver_ = MOUSE_OVER_NONE;
	overPointIndex_ = -1;
    draggingPointIndex_ = -1;
	repaint();
}

void EnveloppeAbstract::mouseDown(const MouseEvent &event) {
	if (overPointIndex_ != -1) {
		draggingPointIndex_ = overPointIndex_;
		startDragX_ = (float)event.x;
		startDragY_ = (float)event.y;
		repaint();
		return;
	}
}

void EnveloppeAbstract::mouseUp(const MouseEvent&) {
	if (draggingPointIndex_ != -1) {
		draggingPointIndex_ = -1;
	}
	setMouseCursor(MouseCursor::NormalCursor);
	repaint();
}

void EnveloppeAbstract::mouseDrag(const MouseEvent &event) {
	if (draggingPointIndex_ == -1) {
		return;
	}
	float slowMoveRatio = (event.mods.isCtrlDown() || event.mods.isRightButtonDown() ? .05f : 1.0f);
	float oldVX = pointList_[draggingPointIndex_]->getX();
	pointList_[draggingPointIndex_]->setX(pointList_[draggingPointIndex_]->getX() + (event.x - startDragX_) / scaleX_ * slowMoveRatio);
	float oldVY = pointList_[draggingPointIndex_]->getY();
	pointList_[draggingPointIndex_]->setY(pointList_[draggingPointIndex_]->getY() - (event.y - startDragY_) / scaleY_ * slowMoveRatio);
	if (! juce::approximatelyEqual(oldVX, pointList_[draggingPointIndex_]->getX())) {
		// Tell listeners_
		notifyObservers(draggingPointIndex_, true);
		startDragX_ = (float)event.x;
	}
	if (! juce::approximatelyEqual(oldVY, pointList_[draggingPointIndex_]->getY())) {
		// Tell listeners_
		notifyObservers(draggingPointIndex_, false);
		startDragY_ = (float)event.y;
	}
	repaint();
}

void EnveloppeAbstract::mouseWheelMove(const MouseEvent& e, const MouseWheelDetails& wheel) {
    if (overPointIndex_ != -1) {
        float delta = e.mods.isCtrlDown() ? .01f : .05f;
        if (isMouseOverX()) {
            pointList_[overPointIndex_]->setX(pointList_[overPointIndex_]->getX() + (wheel.deltaY < 0 ? -delta : delta));
            notifyObservers(overPointIndex_, true);
            repaint();
        }
        else if (isMouseOverY()) {
            pointList_[overPointIndex_]->setY(pointList_[overPointIndex_]->getY() + (wheel.deltaY < 0 ? -delta : delta));
            notifyObservers(overPointIndex_, false);
            repaint();
        }
    }
}

void EnveloppeAbstract::resized()
{
	// This method is where you should set the bounds of any child
	// components that your component contains..
}

int EnveloppeAbstract::getNumberOfPoints() const { return pointList_.size(); }
float EnveloppeAbstract::getX(int index) const { return pointList_[index]->getX(); }
float EnveloppeAbstract::getY(int index) const { return pointList_[index]->getY(); }

void EnveloppeAbstract::setX(int index, float x) { 
    pointList_[index]->setX(x); 
}

void EnveloppeAbstract::setY(int index, float y) { 
    pointList_[index]->setY(y); 
}


