import React from 'react'
import ReactDOM from 'react-dom/client'
import App from './App.tsx'
import './index.css'
import StateProvider from './state-provider.tsx'
import Header from './components/Header.tsx'

ReactDOM.createRoot(document.getElementById('root')!).render(
    <React.StrictMode>
        <StateProvider>
            <Header/>
            <App/>
        </StateProvider>
    </React.StrictMode>
)
