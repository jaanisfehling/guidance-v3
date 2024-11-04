import { ReactNode } from "react";

interface Props {
    children: ReactNode;
}
export default function Warning({ children }: Props) {
    return (
        <div style={{
            padding: '16px',
            backgroundColor: '#f44336',
            color: 'white',
            marginBottom: '15px',
            borderRadius: '5px',
            position: 'relative'
        }}>
            <span style={{
                position: 'absolute',
                top: '8px',
                right: '16px',
                fontSize: '20px',
                cursor: 'pointer'
            }}></span>
            {children} </div>
    )
}
