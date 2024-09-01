import { useContext } from 'react';
import Plot from 'react-plotly.js';
import { StateContext } from '../state-provider';

export default function HDevOverDistance() {
    const state = useContext(StateContext);

    return (
        <Plot data={[{
                x: state?.history.map(s => state?.navMode == "ins" ? s.distance : s.ahrs_x) || [],
                y: state?.history.map(s => state?.navMode == "ins" ? s.h_dev : s.ahrs_h_dev) || [],
                type: 'scatter',
            }]}
            layout={{
                margin: {
                    l: 0,
                    r: 0,
                    b: 0,
                    t: 0
                },
                xaxis: {
                    title: "Distance (m)",
                    autorange: true,
                    autorangeoptions: {
                        include: 5
                    }
                },
                yaxis: {
                    title: "Horizontal Deviation (m)",
                    autorange: true,
                    autorangeoptions: {
                        include: -2.5
                    }
                },
            }}
        />
    )
}