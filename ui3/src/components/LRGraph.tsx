import React, {useEffect, useRef, useState} from 'react';
import {
    Chart as ChartJS,
    CategoryScale,
    LinearScale,
    PointElement,
    LineElement,
    Title,
    Tooltip,
    Legend,
} from 'chart.js';
import { Line } from 'react-chartjs-2';
import GraphPoint from "../models/GraphPoint";
import {useTracked} from "../state";

ChartJS.register(
    CategoryScale,
    LinearScale,
    PointElement,
    LineElement,
    Title,
    Tooltip,
    Legend
);


export const options = {
    responsive: true,
    interaction: {
        mode: 'index' as const,
        intersect: false,
    },
    stacked: false,
    scales: {
        y: {
            type: 'linear' as const,
            display: true,
            position: 'left' as const,
            gridLines: {
                drawOnChartArea: false
            }
        },
        x: {
            position: 'bottom' as const,
            display: false,
            gridLines: {
                drawOnChartArea: false
            }
        }
    },
    plugins: {
        title: {
            display: true,
            text: 'L/R'
        },
        legend: {
            display: false,
        }
    }
};

export interface LRGraphProps {
    maxRange: number,
    targetCurve: GraphPoint[],
    tunneledCurve: GraphPoint[]
}

// eslint-disable-next-line import/no-anonymous-default-export
export default (props: LRGraphProps) => {
    const [state,] = useTracked();
    const chart = useRef(null) as any;

    useEffect(() => {
        chart.current.data.datasets.forEach((dataset: any) => {
            if (dataset.label === "Actual") {
                dataset.data = state.tunneledLRCurve;
                chart.current.update('none');
            }
        });
    }, [state.tunneledLRCurve])

    return (
        <>
            <Line ref={chart} options={options} data={
                {
                    labels: Array.from(Array(props.maxRange).keys()).map(x => x + 1),
                    datasets: [{
                        type: 'line' as const,
                        label: 'Actual',
                        borderColor: '#fa6161',
                        backgroundColor: '#fa6161',
                        borderWidth: 3,
                        fill: false,
                        pointRadius: 1,
                        xAxisID: 'x',
                        data: [],
                        tension: 0.3
                    }]
                }
            }
            />
        </>
    )
}