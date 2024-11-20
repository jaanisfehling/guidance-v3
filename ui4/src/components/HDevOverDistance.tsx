import { useContext, useState } from 'react';
import Plot from 'react-plotly.js';
import { StateContext, StateContextType } from '../state-provider';
import Warning from './Warning';

function getX(state: StateContextType): number[] {
    if (!state)
        return [];
    if (state.navMode == "ins") {
        return state.history.map(s => s.ins_distance);
    } else if (state.navMode == "ahrs") {
        return state.history.map(s => s.ahrs_surface_distance);
    } else if (state.navMode == "offset_ahrs") {
        return state.history.map(s => s.offset_ahrs_x);
    }
    return [];
}

function getY(state: StateContextType): number[] {
    if (!state)
        return [];
    if (state.navMode == "ins") {
        return state.history.map(s => s.ins_h_dev);
    } else if (state.navMode == "ahrs") {
        return state.history.map(s => s.ahrs_h_dev);
    } else if (state.navMode == "offset_ahrs") {
        return state.history.map(s => s.offset_ahrs_y);
    }
    return [];
}
function getCurrentHorizontalDev(state: StateContextType): number {
    let h_dev = 0;
    if (!state) {
        h_dev = 0;
    }
    else if (state.currentState && state.navMode == "ins") {
        h_dev = state.currentState.ins_h_dev;
    } else if (state.currentState && state.navMode == "ahrs") {
        h_dev = state.currentState.ahrs_h_dev;
    } else if (state.currentState && state.navMode == "offset_ahrs") {
        h_dev = state.currentState.offset_ahrs_y;
    }
    return h_dev;

}

export default function HDevOverDistance() {
    const state = useContext(StateContext);
    const [warningVisible, setWarningVisible] = useState(false);
    return (
        <>
            {(getCurrentHorizontalDev(state) > 0.15 || getCurrentHorizontalDev(state) < -0.15) != warningVisible ? setWarningVisible(!warningVisible) : null}
            {warningVisible && <Warning>
                Warning: The current horizontal deviation {getCurrentHorizontalDev(state).toFixed(3)}m exceeds the optimal range
            </Warning>}
            <Plot data={[{
                x: getX(state),
                y: getY(state),
                type: 'scatter',
                mode: 'lines+markers',
            }]}
                layout={{
                    margin: {
                        l: 40,
                        r: 40,
                        b: 40,
                        t: 40
                    },
                    xaxis: {
                        title: "Distance (m)",
                        autorange: true,
                        autorangeoptions: {
                            include: 5
                        },
                        showticklabels: true,

                    },
                    yaxis: {
                        title: "Horizontal  Deviation(m)",
                        autorange: true,
                        autorangeoptions: {
                            include: -2.5
                        },
                        showticklabels: true,

                    },
                }}
            />
        </>
    )
}