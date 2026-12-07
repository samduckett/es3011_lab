#pragma once
#include <Arduino.h>
#include <stdio.h>
#include <avr/pgmspace.h>

/**
 * Base class for per-state behavior.
 *
 * Each class should re implement enter update and exit
 */
class StateActions
{
public:
    virtual void enter() {}
    virtual void update() {}
    virtual void exit() {}
};

template <typename StateEnum, typename EventEnum, int MAX_STATES = 16, int MAX_TRANSITIONS = 32, int MAX_EVENTS = 16>
class FiniteStateMachine
{
public:
    FiniteStateMachine(StateEnum initialState)
        : currentState(initialState), numStates(0), numTransitions(0), numEvents(0), logger(nullptr) {}

    /**
     * Register a callable (void fn(const char*)) to receive log messages.
     * Called on events, transitions, and missing transitions.
     */
    void setLogger(void (*logFn)(const char *))
    {
        logger = logFn;
    }

    /**
     * Register a state action for a given state enum
     */
    void addStateAction(StateEnum state, StateActions *action, const __FlashStringHelper *name = nullptr)
    {
        // replace state action if state already present
        for (int i = 0; i < numStates; i++)
        {
            if (stateKeys[i] == state)
            {
                stateActions[i] = action;
                if (name)
                    stateNames[i] = name;
                return;
            }
        }

        // add state action
        if (numStates < MAX_STATES)
        {
            stateKeys[numStates] = state;
            stateActions[numStates] = action;
            stateNames[numStates] = name;
            numStates++;
        }
    }

    /**
     * Name an event (a flash string, e.g. F("start")) for the graph output.
     */
    void setEventName(EventEnum event, const __FlashStringHelper *name)
    {
        if (numEvents < MAX_EVENTS)
        {
            eventKeys[numEvents] = event;
            eventNames[numEvents] = name;
            numEvents++;
        }
    }

    /**
     * Teleplot state machine graph: sends the states (|enum) and the transitions (|edges)
     * built from addStateAction / addTransition, so it can't get out of sync.
     * tag is the telemetry name, e.g. F("robot.fsm").
     */
    void sendGraph(const __FlashStringHelper *tag)
    {
        Serial.print('>');
        Serial.print(tag);
        Serial.print(':');
        for (int i = 0; i < numStates; i++)
        {
            if (i)
                Serial.print(',');
            printStateName(i);
        }
        Serial.println(F("|enum"));

        Serial.print('>');
        Serial.print(tag);
        Serial.print(':');
        for (int i = 0; i < numTransitions; i++)
        {
            if (i)
                Serial.print(',');
            printStateName(stateIndex(transitionFrom[i]));
            Serial.print('>');
            printStateName(stateIndex(transitionToState[i]));
            Serial.print('=');
            printEventName(transitionEvent[i]);
        }
        Serial.println(F("|edges"));

        printActive(tag);
    }

    /**
     * Call every loop: sends the active state (|stack) whenever it changes.
     */
    void reportState(const __FlashStringHelper *tag)
    {
        if (!reportedValid || reportedState != currentState)
            printActive(tag);
    }

    /**
     * Register a transition for a event state pair and the to_state
     */
    void addTransition(StateEnum from, EventEnum event, StateEnum to)
    {
        if (numTransitions < MAX_TRANSITIONS)
        {
            transitionFrom[numTransitions] = from;
            transitionEvent[numTransitions] = event;
            transitionToState[numTransitions] = to;
            numTransitions++;
        }
    }

    template <size_t SIZE>
    void addTransition(StateEnum (&from)[SIZE], EventEnum event, StateEnum to)
    {
        for (size_t i = 0; i < SIZE; i++)
        {
            addTransition(from[i], event, to);
        }
    }

    /**
     * Calls enter() on the initial state.
     */
    void start()
    {
        log1(PSTR("FSM start: state=%d"), (int)currentState);
        StateActions *action = getAction(currentState);
        if (action)
            (*action).enter();
    }

    /**
     * trigers an event, checks if there is an event for the curent state, if so transitions to the to state
     */
    void processEvent(EventEnum event)
    {
        log2(PSTR("FSM event=%d (state=%d)"), (int)event, (int)currentState);
        for (int i = 0; i < numTransitions; i++)
        {
            if (transitionFrom[i] == currentState && transitionEvent[i] == event)
            {
                transitionTo(transitionToState[i]);
                return;
            }
        }
        log2(PSTR("FSM no transition for event=%d in state=%d"), (int)event, (int)currentState);
    }

    /**
     * Call every loop tick. calls the update in state action
     */
    void update()
    {
        StateActions *action = getAction(currentState);
        if (action)
            (*action).update();
    }

    /**
     * gets the curent state
     */
    StateEnum getState() const { return currentState; }

private:
    StateEnum currentState;

    StateEnum stateKeys[MAX_STATES];
    StateActions *stateActions[MAX_STATES];
    int numStates;

    StateEnum transitionFrom[MAX_TRANSITIONS];
    EventEnum transitionEvent[MAX_TRANSITIONS];
    StateEnum transitionToState[MAX_TRANSITIONS];
    int numTransitions;

    const __FlashStringHelper *stateNames[MAX_STATES];
    EventEnum eventKeys[MAX_EVENTS];
    const __FlashStringHelper *eventNames[MAX_EVENTS];
    int numEvents;
    bool reportedValid = false;
    StateEnum reportedState;

    void (*logger)(const char *);

    void log1(const char *fmt_P, int a)
    {
        if (!logger)
            return;
        char buf[64];
        snprintf_P(buf, sizeof(buf), fmt_P, a);
        logger(buf);
    }

    void log2(const char *fmt_P, int a, int b)
    {
        if (!logger)
            return;
        char buf[64];
        snprintf_P(buf, sizeof(buf), fmt_P, a, b);
        logger(buf);
    }

    int stateIndex(StateEnum state)
    {
        for (int i = 0; i < numStates; i++)
            if (stateKeys[i] == state)
                return i;
        return -1;
    }

    void printStateName(int i)
    {
        if (i >= 0 && stateNames[i])
            Serial.print(stateNames[i]);
        else if (i >= 0)
            Serial.print((int)stateKeys[i]);
        else
            Serial.print(F("?"));
    }

    void printEventName(EventEnum event)
    {
        for (int i = 0; i < numEvents; i++)
        {
            if (eventKeys[i] == event)
            {
                Serial.print(eventNames[i]);
                return;
            }
        }
        Serial.print((int)event);
    }

    void printActive(const __FlashStringHelper *tag)
    {
        reportedState = currentState;
        reportedValid = true;
        Serial.print('>');
        Serial.print(tag);
        Serial.print(':');
        printStateName(stateIndex(currentState));
        Serial.println(F("|stack"));
    }

    StateActions *getAction(StateEnum state)
    {
        for (int i = 0; i < numStates; i++)
            if (stateKeys[i] == state)
                return stateActions[i];
        return nullptr;
    }

    void transitionTo(StateEnum newState)
    {
        if (newState == currentState)
            return;

        log2(PSTR("FSM transition: state=%d -> state=%d"), (int)currentState, (int)newState);

        StateActions *oldAction = getAction(currentState);
        if (oldAction)
            (*oldAction).exit();

        currentState = newState;

        StateActions *newAction = getAction(currentState);
        if (newAction)
            (*newAction).enter();
    }
};